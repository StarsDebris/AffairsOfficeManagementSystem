// =================================================================
// WeekNavigator.cpp —— 周切换控件实现
// =================================================================

#include "WeekNavigator.h"

#include <QHBoxLayout>
#include <QPushButton>

WeekNavigator::WeekNavigator(QWidget* parent) : QWidget(parent)
{
    auto* layout    = new QHBoxLayout(this);
    auto* left_btn  = new QPushButton("◀");
    auto* right_btn = new QPushButton("▶");
    m_spinBox       = new QSpinBox;

    m_spinBox->setRange(1, 17);
    m_spinBox->blockSignals(true); // 构造期间设初始值不触发 valueChanged
    m_spinBox->setValue(1);
    m_spinBox->blockSignals(false);
    m_spinBox->setPrefix("第");
    m_spinBox->setSuffix("周");
    m_spinBox->setFixedWidth(100);
    m_spinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);

    // ◀ 按钮 → 周数减 1（超出范围由 setRange 自动截断）
    connect(left_btn, &QPushButton::clicked, this, [this]() {
        m_spinBox->setValue(m_spinBox->value() - 1);
    });

    // ▶ 按钮 → 周数加 1
    connect(right_btn, &QPushButton::clicked, this, [this]() {
        m_spinBox->setValue(m_spinBox->value() + 1);
    });

    // 周数变化 → 转发信号给外部
    connect(m_spinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int weekNum) {
        emit weekChanged(weekNum);
    });

    layout->addWidget(left_btn);
    layout->addWidget(m_spinBox);
    layout->addWidget(right_btn);
}

void WeekNavigator::setWeek(int week)
{
    m_spinBox->setValue(week);
}
