// =================================================================
// DutyScheduleModel.cpp —— 排班数据模型实现
// =================================================================

#include "DutyScheduleModel.h"
#include "database/AssignmentDAO.h"
#include "database/DutySlotDAO.h"
#include "utils/Constants.h"

#include <QColor>
#include <QMap>

// =================================================================
// 构造：将父类指针传递即可，无需额外初始化
// =================================================================

DutyScheduleModel::DutyScheduleModel(QObject* parent) : QAbstractTableModel(parent) {}

// =================================================================
// rowCount / columnCount —— 固定 12 行 × 7 列
// =================================================================
// parent 参数是 Qt 树形模型的残影，表格模型永远传空索引，用 Q_UNUSED 忽略

int DutyScheduleModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return 12;
}

int DutyScheduleModel::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return 7;
}

// =================================================================
// data() —— ★ MVD 最核心的函数
// =================================================================
// 每次 View 要显示一个格子，Qt 就调一次这个函数。
// 根据 role 返回不同类型的数据：
//   DisplayRole  → 格子里的文字（学生名 / 空字符串）
//   BackgroundRole → 格子的背景色（绿/白）
//   UserRole     → 隐藏数据（slotId，点击时取出）
//
// 对比 QTableWidget 版本：
//   item->setText(name)           ↔ data(DisplayRole) return name
//   item->setBackground(color)     ↔ data(BackgroundRole) return QColor
//   item->setData(UserRole, id)   ↔ data(UserRole) return id

QVariant DutyScheduleModel::data(const QModelIndex& index, int role) const
{
    int row              = index.row();       // 0-11
    int col              = index.column();    // 0-6
    const CellInfo& cell = m_cells[row][col]; // 数据源在此

    if (role == Qt::DisplayRole)
        return cell.studentName; // 已排班=学生名，空闲=空串

    if (role == Qt::BackgroundRole)
        return cell.hasAssignment ? QColor(Constants::COLOR_CELL_ASSIGNED) // 已排班 → 绿色
                                  : QColor(Constants::COLOR_CELL_FREE);    // 空闲 → 白色

    if (role == Qt::UserRole)
        return cell.slotId; // 点击时取回时段 ID

    if (role == Qt::UserRole + 1)
        return cell.studentId; // 取回学生ID

    if (role == Qt::UserRole + 2)
        return cell.assignment;

    if (role == Qt::UserRole + 3)
        return cell.version; // 乐观锁版本号——右键"重新分配"时取回

    return {}; // 不认识的 role 不处理
}

// =================================================================
// headerData() —— 行列标题
// =================================================================
// section 是行号/列号（0开始），orientation 区分行标题还是列标题

QVariant DutyScheduleModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
        return {}; // 不是问文字就忽略

    if (orientation == Qt::Horizontal)                         // 列标题
        return QString(Constants::WEEKDAY_NAMES[section + 1]); // 下标+1，跳过[0]占位

    return QString(Constants::PERIOD_NAMES[section + 1]); // 行标题
}

// =================================================================
// loadWeek() —— 从数据库加载数据后通知 View 重绘
// =================================================================
// 对比 WeekGridView::loadWeek()：
//   之前：m_table->clearContents() + setItem 逐格填 84 次
//   现在：改 m_cells 数组 + beginResetModel/endResetModel 一次重绘

bool DutyScheduleModel::loadWeek(int weekNum)
{
    DutySlotDAO dslotDao;
    AssignmentDAO assignDao;

    QList<DutySlot> dslots        = dslotDao.getByWeek(weekNum);
    QList<Assignment> assignments = assignDao.getByWeek(weekNum);

    // O(n) 构建 slotId→Assignment 映射，后面遍历时段时 O(1) 查找
    QMap<int, Assignment> assignMap;
    for (const auto& a : assignments)
        assignMap.insert(a.dutySlotId, a);

    // ★ 通知 View："我要换全部数据了，别读 m_cells"
    beginResetModel();

    // 重置 84 个格子为默认状态——替代 QTableWidget 的 clearContents
    for (int r = 0; r < 12; ++r)
        for (int c = 0; c < 7; ++c)
            m_cells[r][c] = CellInfo{};

    // 遍历时段，一个时段占多行（startPeriod ~ endPeriod-1）
    for (const auto& slot : dslots) {
        int col = slot.dayOfWeek - 1;

        for (int p = slot.startPeriod; p <= slot.endPeriod; ++p) {
            int row = p - 1;
            m_cells[row][col].slotId = slot.id;

            if (assignMap.contains(slot.id)) {
                const Assignment& a = assignMap[slot.id];
                m_cells[row][col].hasAssignment = true;
                m_cells[row][col].studentName   = a.studentName;
                m_cells[row][col].studentId     = a.studentId;
                m_cells[row][col].assignment    = a.id;
                m_cells[row][col].version       = a.version; // 乐观锁版本
            } else {
                m_cells[row][col].hasAssignment = false;
            }
        }
    }

    // ★ 通知 View："换完了，可以重绘了"——View 会重新调 84 次 data()
    endResetModel();

    return true;
}
