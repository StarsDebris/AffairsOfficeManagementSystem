// =================================================================
// ExportDialog.cpp —— 导出对话框实现
// =================================================================
// 流程：onBrowse 选路径 → onExport 执行导出 → 弹窗通知结果
// =================================================================

#include "ExportDialog.h"
#include "export/ExportManager.h"

#include <QComboBox>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSettings>
#include <QSpinBox>
#include <QVBoxLayout>

ExportDialog::ExportDialog(QWidget* parent) : QDialog(parent)
{
    setWindowTitle("导出排班表");

    auto* layout = new QVBoxLayout(this);

    // 周数选择——QSpinBox 1-17
    layout->addWidget(new QLabel("选择周数：", this));
    m_weekSpin = new QSpinBox(this);
    m_weekSpin->setRange(1, 17);
    m_weekSpin->setValue(1);
    layout->addWidget(m_weekSpin);

    // 格式选择——QComboBox，itemData 存储 ExportManager::Format 枚举值
    layout->addWidget(new QLabel("导出格式：", this));
    m_formatCombo = new QComboBox(this);
    m_formatCombo->addItem("PDF", ExportManager::Pdf);
    m_formatCombo->addItem("CSV (Excel)", ExportManager::Csv);
    layout->addWidget(m_formatCombo);

    // 文件路径——QLineEdit + 浏览按钮
    layout->addWidget(new QLabel("保存目录：", this));
    auto* pathLayout = new QHBoxLayout();
    m_pathEdit       = new QLineEdit(this);
    m_pathEdit->setPlaceholderText("选择保存路径...");
    // 读取设置页保存的默认导出目录
    QSettings settings("DutyScheduler", "StudentAffairsOffice");
    QString defaultPath = settings.value("exportPath").toString();
    if (!defaultPath.isEmpty())
        m_pathEdit->setText(defaultPath);
    m_browseBtn = new QPushButton("浏览", this);
    pathLayout->addWidget(m_pathEdit);
    pathLayout->addWidget(m_browseBtn);
    layout->addLayout(pathLayout);

    // 导出 + 关闭按钮
    m_exportBtn     = new QPushButton("导出", this);
    auto* btnLayout = new QHBoxLayout();
    btnLayout->addWidget(m_exportBtn);
    auto* closeBtn = new QPushButton("关闭", this);
    btnLayout->addWidget(closeBtn);
    layout->addLayout(btnLayout);

    connect(m_browseBtn, &QPushButton::clicked, this, &ExportDialog::onBrowse);
    connect(m_exportBtn, &QPushButton::clicked, this, &ExportDialog::onExport);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::reject);
}

void ExportDialog::onBrowse()
{
    // 选文件夹——文件名由程序按"第N周_排班表.pdf"自动生成
    QString dir = QFileDialog::getExistingDirectory(this, "选择保存目录");
    if (!dir.isEmpty())
        m_pathEdit->setText(dir);
}

void ExportDialog::onExport()
{
    if (m_pathEdit->text().isEmpty())
        return;

    // 拼接文件名：第1周_排班表.pdf 或 .csv
    auto fmt = static_cast<ExportManager::Format>(m_formatCombo->currentData().toInt());
    QString ext  = (fmt == ExportManager::Pdf) ? ".pdf" : ".csv";
    QString path = m_pathEdit->text() + "/第" + QString::number(m_weekSpin->value()) + "周_排班表" + ext;

    bool ok = ExportManager::exportWeek(m_weekSpin->value(), fmt, path);

    QMessageBox msg(QMessageBox::Information, "导出", ok ? "导出成功！" : "导出失败，请重试。");
    msg.setStyleSheet("QLabel{color:#000000;}");
    msg.exec();

    if (ok)
        accept();
}
