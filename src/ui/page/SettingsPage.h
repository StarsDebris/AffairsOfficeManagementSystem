#pragma once
#include <QWidget>

class QLabel;
class QLineEdit;
class QPushButton;

class SettingsPage : public QWidget {
    Q_OBJECT
public:
    explicit SettingsPage(QWidget* parent = nullptr);

signals:
    void backRequested();

private slots:
    void onBrowse();
    void onSave();

private:
    QLineEdit* m_exportPath;
    QLabel* m_statusLabel;
};
