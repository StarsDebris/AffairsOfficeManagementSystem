// =================================================================
// SchedulerView.h —— 排班工作区（MVD 方案）
// =================================================================
// QAbstractTableModel + QTableView 替代了原来的 QTableWidget。
// 布局：QVBoxLayout
//   ├─ WeekNavigator（◀ 1-17周 ▶）
//   └─ QTableView + DutyScheduleModel（12行×7列排班网格）
// 信号：cellClicked(int slotId) 转发到外部（将来给 SlotDetailDialog）
// =================================================================

#pragma once
#include "panels/DetailPanel.h"
#include "panels/StudentPanel.h"
#include "widgets/DutyScheduleModel.h"

#include <QWidget>

class SchedulerView : public QWidget {
    Q_OBJECT
public:
    explicit SchedulerView(QWidget* parent = nullptr);
    int currentWeek() const;
    void refresh();
    /// 登录成功后由 MainWindow 注入当前用户 id（用于审计日志）
    void setUserId(int userId) { m_userId = userId; }
signals:
    /// 用户点击某个格子时发出，携带 duty_slots.id
    void cellClicked(int slotId);
    void studentClicked(int stuId);
    void addStudentRequested();

private slots:
    void onCellClicked(int slotId);

private:
    DutyScheduleModel* m_model;
    StudentPanel* m_stu_panel;
    DetailPanel* m_detail_panel;
    int m_weekNum;
    int m_slotId;
    int m_userId = 0; // 当前登录用户 id
};
