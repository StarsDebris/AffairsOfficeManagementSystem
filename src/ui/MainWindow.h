// =================================================================
// MainWindow.h —— 主窗口
// =================================================================
// page 0 = 登录页  page 1 = 首页  page 2 = 排班工作区
// =================================================================

#pragma once
#include <QMainWindow>

class QStackedWidget;
class QAction;
class QPushButton;
class SchedulerView;
class LoginPage;
class UserManagementPage;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void showHome();
    void showScheduler();
    void onLogout();

private:
    QString m_currentRole;
    QStackedWidget* m_stackedWidget = nullptr;
    SchedulerView* m_schedulerView  = nullptr;
    QAction* m_backAction           = nullptr;
    int m_currentUserId             = 0;

    LoginPage* m_loginPage             = nullptr;
    UserManagementPage* m_userMgmtPage = nullptr;
    QPushButton* m_avatarBtn           = nullptr;
    QPushButton* m_settingsBtn         = nullptr;
    QPushButton* m_btnUsers            = nullptr;
};
