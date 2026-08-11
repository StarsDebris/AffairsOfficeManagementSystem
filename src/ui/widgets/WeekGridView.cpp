// =================================================================
// WeekGridView.cpp —— 排班网格实现（QTableWidget 方案）
// =================================================================

#include "WeekGridView.h"
#include "database/AssignmentDAO.h"
#include "database/DutySlotDAO.h"
#include "utils/Constants.h"

#include <QTableWidget>
#include <QVBoxLayout>

// =================================================================
// 构造函数：初始化 12×7 表格，设行列标题，连信号
// =================================================================

WeekGridView::WeekGridView(QWidget* parent) : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    m_table      = new QTableWidget(12, 7); // 12 节次 7 天

    // 列标题：周一 ~ 周日（Constants::WEEKDAY_NAMES 下标 1-7）
    QStringList weekLabels;
    for (int d = 1; d <= 7; ++d)
        weekLabels << Constants::WEEKDAY_NAMES[d];

    // 行标题：第1节 08:00-08:45 ~ 第12节 20:30-21:15（下标 1-12）
    QStringList periodLabels;
    for (int p = 1; p <= 12; ++p)
        periodLabels << Constants::PERIOD_NAMES[p];

    m_table->setHorizontalHeaderLabels(weekLabels);
    m_table->setVerticalHeaderLabels(periodLabels);

    layout->addWidget(m_table); // table 填满整个 WeekGridView

    // QTableWidget 的 cellClicked(row,col) → 取出格子里藏的 slotId → 转发
    connect(m_table, &QTableWidget::cellClicked, this, [this](int row, int col) {
        auto* item = m_table->item(row, col);
        if (!item)
            return;                                    // 空格子（无 QTableWidgetItem）忽略
        int slotId = item->data(Qt::UserRole).toInt(); // 取回 loadWeek 时存的时段 ID
        emit cellClicked(slotId);
    });
}

// =================================================================
// loadWeek() —— 加载第 weekNum 周的数据并渲染
// =================================================================
// 流程：查时段 → 查分配 → 构建 slotId→Assignment 映射 → clearContents → 填格子着色

bool WeekGridView::loadWeek(int weekNum)
{
    DutySlotDAO dslotDao;
    AssignmentDAO assignDao;

    QList<DutySlot> dslots        = dslotDao.getByWeek(weekNum);
    QList<Assignment> assignments = assignDao.getByWeek(weekNum);

    // 构建 slotId → Assignment 映射，遍历时段时 O(1) 查找是否已排班
    QMap<int, Assignment> assignMap;
    for (const auto& a : assignments)
        assignMap.insert(a.dutySlotId, a);

    m_table->clearContents(); // 清空旧数据（周切换时不留残影）

    for (const auto& slot : dslots) {
        int row    = slot.startPeriod - 1; // 节次 1-12 → 行 0-11
        int col    = slot.dayOfWeek - 1;   // 周一~周日 → 列 0-6
        auto* item = new QTableWidgetItem;

        if (assignMap.contains(slot.id)) {
            // 此时段已排班 → 显示学生名 + 绿色
            Assignment a = assignMap[slot.id];
            item->setText(a.studentName);
            item->setBackground(QColor(Constants::COLOR_CELL_ASSIGNED));
        } else {
            // 此时段空闲 → 白色
            item->setBackground(QColor(Constants::COLOR_CELL_FREE));
        }

        // 在格子里隐藏存储时段 ID，点击时通过 Qt::UserRole 取回
        item->setData(Qt::UserRole, slot.id);
        m_table->setItem(row, col, item);
    }

    return true;
}
