// =================================================================
// WeekNavigator.h —— 周切换控件
// =================================================================
// 水平排列：◀ 按钮 + QSpinBox(1-17) + ▶ 按钮
// 用户点击按钮或修改数值 → emit weekChanged(weekNum)
// =================================================================

#pragma once
#include <QSpinBox>
#include <QWidget>

class WeekNavigator : public QWidget {
    Q_OBJECT
public:
    explicit WeekNavigator(QWidget* parent = nullptr);

    /// 外部设置当前周数（如默认显示第 1 周）
    void setWeek(int week);

signals:
    /// 周数改变时发出，外部 connect 此信号以刷新 WeekGridView
    void weekChanged(int weekNum);

private:
    QSpinBox* m_spinBox;  // 范围 1-17，前缀"第"，后缀"周"
};
