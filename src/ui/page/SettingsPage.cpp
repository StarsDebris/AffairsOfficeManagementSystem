#include "SettingsPage.h"

#include <QFileDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSettings>
#include <QVBoxLayout>

SettingsPage::SettingsPage(QWidget* parent) : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setAlignment(Qt::AlignCenter);

    auto* card = new QWidget;
    card->setObjectName("settingsCard");
    card->setFixedWidth(420);
    card->setStyleSheet(
        "#settingsCard { background: white; border-radius: 8px; "
        "border: 1px solid #E0E0E0; padding: 24px; }");
    auto* layout = new QVBoxLayout(card);
    layout->setSpacing(16);

    auto* title = new QLabel("系统设置");
    title->setStyleSheet("font-size: 20px; font-weight: bold; color: #212121;");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    layout->addWidget(new QLabel("默认导出目录"));
    auto* pathRow = new QHBoxLayout;
    m_exportPath  = new QLineEdit;
    m_exportPath->setPlaceholderText("选择导出文件的默认保存目录...");
    QSettings s("DutyScheduler", "StudentAffairsOffice");
    m_exportPath->setText(s.value("exportPath").toString());
    auto* browseBtn = new QPushButton("浏览");
    pathRow->addWidget(m_exportPath);
    pathRow->addWidget(browseBtn);
    layout->addLayout(pathRow);

    m_statusLabel = new QLabel;
    m_statusLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_statusLabel);

    auto* btnRow  = new QHBoxLayout;
    auto* saveBtn = new QPushButton("保存");
    auto* backBtn = new QPushButton("返回");
    backBtn->setStyleSheet("QPushButton { background:#E0E0E0; color:#424242; }");
    btnRow->addWidget(backBtn);
    btnRow->addWidget(saveBtn);
    layout->addLayout(btnRow);

    root->addWidget(card);

    connect(browseBtn, &QPushButton::clicked, this, &SettingsPage::onBrowse);
    connect(saveBtn,   &QPushButton::clicked, this, &SettingsPage::onSave);
    connect(backBtn,   &QPushButton::clicked, this, &SettingsPage::backRequested);
}

void SettingsPage::onBrowse()
{
    QString dir = QFileDialog::getExistingDirectory(this, "选择默认导出目录");
    if (!dir.isEmpty()) m_exportPath->setText(dir);
}

void SettingsPage::onSave()
{
    QSettings s("DutyScheduler", "StudentAffairsOffice");
    s.setValue("exportPath", m_exportPath->text());
    m_statusLabel->setStyleSheet("color: #43A047;");
    m_statusLabel->setText("设置已保存");
}
