// =================================================================
// DutyScheduleModel.h —— 排班数据模型（MVD 中的 M）
// =================================================================
// 继承 QAbstractTableModel，重写三个纯虚函数：
//   rowCount() → 12 | columnCount() → 7
//   data(index, role) → 按 role 返回文字/颜色/slotId
//   headerData(section, orientation, role) → 返回行列标题
//
// 与 WeekGridView 的对比：
//   QTableWidget：84 个 QTableWidgetItem 分散存放数据
//   本文件：    m_cells[12][7] 集中存放，View 通过 data() 间接访问
// =================================================================

#pragma once

#include <QAbstractTableModel>

/// 单个格子的数据（替代 QTableWidgetItem）
struct CellInfo {
    int studentId      = 0;
    int slotId         = 0;
    int assignment     = 0;
    int version        = 0;   // ★ 乐观锁版本号——重新分配时随 assignment 一起读出
    bool hasAssignment = false;
    QString studentName;
};

class DutyScheduleModel : public QAbstractTableModel {
    Q_OBJECT
public:
    explicit DutyScheduleModel(QObject* parent = nullptr);

    /// Qt 询问："总共多少行？" → 永远返回 12（12 节次）
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;

    /// Qt 询问："总共多少列？" → 永远返回 7（周一~周日）
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;

    /// ★ 核心：Qt 询问"第 row 行第 col 列的 role 是什么？"
    /// @param role Qt::DisplayRole(文字) / BackgroundRole(颜色) / UserRole(slotId)
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

    /// Qt 询问："第 section 行/列的标题是什么？"
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    /// 从数据库加载第 weekNum 周的数据并刷新 View
    bool loadWeek(int weekNum);

private:
    CellInfo m_cells[12][7]; // 12 行（节次）× 7 列（星期），全部数据源
};
