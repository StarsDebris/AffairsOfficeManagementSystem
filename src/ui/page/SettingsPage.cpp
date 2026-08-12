#include "SettingsPage.h"
#include "database/AuditDAO.h"

#include <QDateTime>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QShowEvent>
#include <QSettings>
#include <QSpinBox>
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
        "border: 1px solid #E0E0E0; padding: 24px; }"
    );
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

    // =============================================================
    // 审计日志卡片：查看总数 + 按保留天数清理
    // =============================================================
    auto* logCard = new QWidget;
    logCard->setObjectName("logCard");
    logCard->setFixedWidth(420);
    logCard->setStyleSheet(
        "#logCard { background: white; border-radius: 8px; "
        "border: 1px solid #E0E0E0; padding: 24px; }"
    );
    auto* logLayout = new QVBoxLayout(logCard);
    logLayout->setSpacing(16);

    auto* logTitle = new QLabel("审计日志");
    logTitle->setStyleSheet("font-size: 20px; font-weight: bold; color: #212121;");
    logTitle->setAlignment(Qt::AlignCenter);
    logLayout->addWidget(logTitle);

    m_logCountLabel = new QLabel;
    m_logCountLabel->setAlignment(Qt::AlignCenter);
    m_logCountLabel->setStyleSheet("font-size: 14px; color: #424242;");
    logLayout->addWidget(m_logCountLabel);

    auto* retentionRow = new QHBoxLayout;
    retentionRow->addStretch();
    retentionRow->addWidget(new QLabel("保留天数"));
    m_retentionDays = new QSpinBox;
    m_retentionDays->setRange(1, 3650);
    m_retentionDays->setValue(90);
    m_retentionDays->setSuffix(" 天");
    retentionRow->addWidget(m_retentionDays);
    retentionRow->addStretch();
    logLayout->addLayout(retentionRow);

    m_logStatusLabel = new QLabel;
    m_logStatusLabel->setAlignment(Qt::AlignCenter);
    logLayout->addWidget(m_logStatusLabel);

    auto* cleanupBtn = new QPushButton("清理");
    cleanupBtn->setStyleSheet(
        "QPushButton { background: #E53935; color: white; }"
        "QPushButton:hover { background: #D32F2F; }"
    );
    logLayout->addWidget(cleanupBtn);

    root->addWidget(logCard);

    connect(browseBtn, &QPushButton::clicked, this, &SettingsPage::onBrowse);
    connect(saveBtn, &QPushButton::clicked, this, &SettingsPage::onSave);
    connect(backBtn, &QPushButton::clicked, this, &SettingsPage::backRequested);
    connect(cleanupBtn, &QPushButton::clicked, this, &SettingsPage::onCleanupLogs);
}

void SettingsPage::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    refreshLogCount();
}

void SettingsPage::onBrowse()
{
    QString dir = QFileDialog::getExistingDirectory(this, "选择默认导出目录");
    if (!dir.isEmpty())
        m_exportPath->setText(dir);
}

void SettingsPage::onSave()
{
    QSettings s("DutyScheduler", "StudentAffairsOffice");
    s.setValue("exportPath", m_exportPath->text());
    m_statusLabel->setStyleSheet("color: #43A047;");
    m_statusLabel->setText("设置已保存");
}

void SettingsPage::onCleanupLogs()
{
    const int days   = m_retentionDays->value();
    QDateTime cutoff = QDateTime::currentDateTime().addDays(-days);

    if (QMessageBox::question(this, "确认", QString("确定删除 %1 天前的日志吗？").arg(days))
        != QMessageBox::Yes) {
        return;
    }

    const int removed = AuditDAO::cleanupBefore(cutoff);
    if (removed >= 0) {
        m_logStatusLabel->setStyleSheet("color: #43A047;");
        m_logStatusLabel->setText(QString("已删除 %1 条").arg(removed));
        refreshLogCount();
    } else {
        m_logStatusLabel->setStyleSheet("color: #E53935;");
        m_logStatusLabel->setText("清理失败，请检查数据库连接");
    }
}

void SettingsPage::refreshLogCount()
{
    const int total = AuditDAO::count();
    if (total >= 0)
        m_logCountLabel->setText(QString("当前日志：%1 条").arg(total));
    else
        m_logCountLabel->setText("当前日志：读取失败");
}
