#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QTextEdit>

class ImportDialog : public QDialog {
    Q_OBJECT
public:
    explicit ImportDialog(QWidget* parent = nullptr);

private slots:
    void onBrowse();      // 浏览文件
    void onStartImport(); // 开始导入

private:
    QLineEdit* m_filePath;
    QProgressBar* m_progressBar;
    QTextEdit* m_log;
    QPushButton* m_browseBtn;
    QPushButton* m_startBtn;
    QPushButton* m_closeBtn;
};