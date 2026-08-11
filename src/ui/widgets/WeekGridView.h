// =================================================================
// WeekGridView.h —— 排班网格视图（QTableWidget 方案）
// =================================================================
// 显示 12 行（节次）× 7 列（星期）的排班表。
// - loadWeek() 从数据库加载指定周的数据并着色
// - cellClicked(slotId) 信号转发格子点击，携带 duty_slots.id
// - Qt::UserRole 在每个格子中隐藏存储时段 ID，点击时取回
//
// QTableWidget 方案（上午）：数据与视图耦合，适合快速出图。
// 下午将重构为 MVD（QAbstractTableModel + QStyledItemDelegate）。
// =================================================================

#pragma once
#include <QTableWidget>
#include <QWidget>

class WeekGridView : public QWidget {
    Q_OBJECT
public:
    explicit WeekGridView(QWidget* parent = nullptr);

    /// 加载第 weekNum 周的数据：查时段 → 查分配 → 构建 slotId→Assignment 映射 → 填格子着色
    bool loadWeek(int weekNum);

signals:
    /// 用户点击某个格子时发出，携带该格子对应的 duty_slots.id
    void cellClicked(int slotId);

private:
    QTableWidget* m_table; // 12 行（节次）× 7 列（星期），栈对象随 WeekGridView 生命周期
};
