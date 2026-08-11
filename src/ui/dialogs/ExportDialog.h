// =================================================================
// ExportDialog.h —— 导出对话框
// =================================================================
// 功能：选周数 → 选格式（PDF/CSV） → 选保存路径 → 导出
// 内部通过 ExportManager 分发到具体 Exporter
// =================================================================

#pragma once
#include <QDialog>

class QSpinBox;     // 周数微调器 1-17
class QComboBox;    // 格式下拉框 PDF/CSV
class QLineEdit;    // 保存路径输入框
class QPushButton;

class ExportDialog : public QDialog {
    Q_OBJECT
public:
    explicit ExportDialog(QWidget* parent = nullptr);

private slots:
    void onBrowse();  // 打开文件选择对话框
    void onExport();  // 执行导出

private:
    QSpinBox* m_weekSpin;
    QComboBox* m_formatCombo;
    QLineEdit* m_pathEdit;
    QPushButton* m_browseBtn;
    QPushButton* m_exportBtn;
};
