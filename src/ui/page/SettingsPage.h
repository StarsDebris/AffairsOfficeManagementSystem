#pragma once
#include <QWidget>

class QLabel;
class QLineEdit;
class QPushButton;
class QShowEvent;
class QSpinBox;

class SettingsPage : public QWidget {
    Q_OBJECT
public:
    explicit SettingsPage(QWidget* parent = nullptr);

signals:
    void backRequested();

protected:
    void showEvent(QShowEvent* event) override;

private slots:
    void onBrowse();
    void onSave();
    void onCleanupLogs();

private:
    void refreshLogCount();

    QLineEdit* m_exportPath;
    QLabel* m_statusLabel;
    QLabel* m_logCountLabel;
    QSpinBox* m_retentionDays;
    QLabel* m_logStatusLabel;
};
