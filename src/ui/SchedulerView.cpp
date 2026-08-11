// =================================================================
// SchedulerView.cpp —— 排班工作区实现（MVD 方案）
// =================================================================
// 信号流：
//   WeekNavigator::weekChanged → DutyScheduleModel::loadWeek → begin/endResetModel → data() 重绘
//   QTableView::clicked → 取出 UserRole(slotId) → emit cellClicked
// =================================================================

#include "SchedulerView.h"
#include "database/AssignmentDAO.h"
#include "database/AuditDAO.h"
#include "dialogs/SlotDetailDialog.h"
#include "panels/StudentPanel.h"
#include "widgets/DutyScheduleModel.h"
#include "widgets/WeekNavigator.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QMenu>
#include <QMessageBox>
#include <QTableView>
#include <QTimer>
#include <QVBoxLayout>

SchedulerView::SchedulerView(QWidget* parent) : QWidget(parent)
{
    m_stu_panel    = new StudentPanel(this);
    m_detail_panel = new DetailPanel(this);

    auto* layout     = new QVBoxLayout(this);
    auto* mid_layout = new QHBoxLayout();

    // 12*7 的表格
    m_model         = new DutyScheduleModel(this); // 数据层：持有一份 m_cells[12][7]
    auto* tableView = new QTableView;              // 视图层：不存数据，只负责显示
    auto* navigator = new WeekNavigator(this);     // 控制器：用户切换周数

    // ★ Model ↔ View 绑定——之后 View 自动从 Model 取数据
    tableView->setModel(m_model);
    tableView->verticalHeader()->setDefaultSectionSize(45);                    // 默认行高 40px
    tableView->verticalHeader()->setMinimumSectionSize(45);                    // 最小行高 30px
    tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); // 全屏自动行宽
    tableView->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);   // 全屏自动列宽

    mid_layout->addWidget(tableView, 3);
    mid_layout->addWidget(m_stu_panel, 1);

    layout->addWidget(navigator, 1);
    layout->addLayout(mid_layout, 15);
    layout->addWidget(m_detail_panel, 3);

    m_weekNum = 1;
    // 用户切周 → Model 重新加载 → View 自动刷新
    connect(navigator, &WeekNavigator::weekChanged, this, [this](int week) {
        m_weekNum = week;
        m_model->loadWeek(week);
    });

    // 延迟加载——避免构造阶段 MySQL 连接阻塞窗口显示
    QTimer::singleShot(0, m_model, [this]() { m_model->loadWeek(1); });

    // 单击 → 预览（更新右侧空闲列表 + 底部详情）
    connect(tableView, &QTableView::clicked, this, [this](const QModelIndex& index) {
        int slotId = m_model->data(index, Qt::UserRole).toInt();
        int stuId  = m_model->data(index, Qt::UserRole + 1).toInt();
        if (slotId > 0) {
            m_stu_panel->showFreeStudents(slotId, m_weekNum);
            m_detail_panel->showSlotInfo(slotId);
        }
        if (stuId > 0)
            emit studentClicked(stuId);
    });

    // 双击 → 仅空闲格子弹出排班对话框（已排班需右键重新分配）
    connect(tableView, &QTableView::doubleClicked, this, [this](const QModelIndex& index) {
        int slotId = m_model->data(index, Qt::UserRole).toInt();
        int stuId  = m_model->data(index, Qt::UserRole + 1).toInt();
        if (slotId > 0 && stuId <= 0)  // 有时段且未分配才弹窗
            emit cellClicked(slotId);
    });

    // 右键菜单：空闲=排班  已分配=重新分配+删除
    tableView->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(tableView, &QTableView::customContextMenuRequested, this, [this, tableView](const QPoint& pos) {
        QModelIndex index = tableView->indexAt(pos);
        if (!index.isValid())
            return;
        int slotId   = m_model->data(index, Qt::UserRole).toInt();
        int stuId    = m_model->data(index, Qt::UserRole + 1).toInt();
        int assignId = m_model->data(index, Qt::UserRole + 2).toInt();
        if (slotId <= 0)
            return;

        QMenu menu;
        if (stuId > 0) {
            // 已排班——只能右键操作
            QAction* reassign = menu.addAction("重新分配");
            QAction* del      = menu.addAction("删除分配");
            QAction* chosen   = menu.exec(tableView->viewport()->mapToGlobal(pos));
            if (chosen == reassign) {
                // ★ 乐观锁重新分配：不删旧记录，直接更新同一行并校验版本
                int version = m_model->data(index, Qt::UserRole + 3).toInt();
                SlotDetailDialog dlg(slotId, m_weekNum, this);
                if (dlg.exec() == QDialog::Accepted) {
                    int newStudentId = dlg.selectedStudentId();
                    if (newStudentId > 0) {
                        if (AssignmentDAO().reassign(assignId, newStudentId, version)) {
                            AuditDAO::log(m_userId, "UPDATE", "duty_assignments", assignId,
                                          "", QString::number(newStudentId));
                        } else {
                            // numRowsAffected()==0 = 版本不匹配，别人已改过这条记录
                            QMessageBox::warning(this, "操作冲突",
                                                 "该时段数据已被他人修改，请刷新后再试");
                        }
                    }
                }
                refresh();
            } else if (chosen == del) {
                AssignmentDAO().remove(assignId);
                AuditDAO::log(m_userId, "DELETE", "duty_assignments", assignId, "", "");
                refresh();
            }
        } else {
            // 空闲格子——右键也可排班（和双击等效）
            QAction* assign = menu.addAction("排班");
            if (menu.exec(tableView->viewport()->mapToGlobal(pos)) == assign)
                emit cellClicked(slotId);
        }
    });

    connect(m_stu_panel, &StudentPanel::addStudentRequested, this, &SchedulerView::addStudentRequested);
}

int SchedulerView::currentWeek() const
{
    return m_weekNum;
}

void SchedulerView::refresh()
{
    m_model->loadWeek(m_weekNum);
}

void SchedulerView::onCellClicked(int slotId)
{
    m_stu_panel->showFreeStudents(slotId, m_weekNum);
    m_detail_panel->showSlotInfo(slotId);

    emit cellClicked(slotId);
}
