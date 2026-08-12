// =================================================================
// MainWindow.h —— 主窗口
// =================================================================
// page 0 = 登录页  page 1 = 首页  page 2 = 排班工作区
// =================================================================

#pragma once
#include <QMainWindow>

class QStackedWidget;
class QAction;
class SchedulerView;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void showHome();
    void showScheduler();

private:
    QString m_currentRole;
    QStackedWidget* m_stackedWidget = nullptr;
    SchedulerView* m_schedulerView  = nullptr;
    QAction* m_backAction           = nullptr;
    int m_currentUserId             = 0;
};
