// =================================================================
// MainWindow.cpp —— 主窗口实现
// =================================================================
// page 0 = 登录页  page 1 = 首页  page 2 = 排班工作区
// =================================================================

#include "MainWindow.h"
#include "database/AssignmentDAO.h"
#include "database/AuditDAO.h"
#include "database/ConnectionPool.h"
#include "database/StudentDAO.h"
#include "page/LoginPage.h"
#include "page/SettingsPage.h"
#include "page/UserManagementPage.h"
#include "page/UserProfilePage.h"
#include "ui/SchedulerView.h"
#include "ui/dialogs/ExportDialog.h"
#include "ui/dialogs/ImportDialog.h"
#include "ui/dialogs/SlotDetailDialog.h"
#include "ui/dialogs/StudentEditDialog.h"
#include "utils/DbConfig.h"

#include <QAction>
#include <QLabel>
#include <QMessageBox>
#include <QPainter>
#include <QPushButton>
#include <QStackedWidget>
#include <QStatusBar>
#include <QTimer>
#include <QToolBar>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
    setWindowTitle("学生工作办公室管理系统");

    // 用代码画窗口图标（双环交错）
    QPixmap pm(64, 64);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setBrush(QColor("#1565C0"));
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(0, 0, 64, 64, 14, 14);
    QPen ring(Qt::white, 4);
    ring.setCapStyle(Qt::RoundCap);
    p.setPen(ring);
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(QPointF(26, 28), 13, 13);
    p.setPen(QPen(QColor("#BBDEFB"), 4));
    p.drawEllipse(QPointF(38, 36), 13, 13);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(255, 255, 255, 150));
    p.drawEllipse(QPointF(32, 32), 4, 4);
    p.end();
    setWindowIcon(pm);

    resize(1440, 960);

    m_stackedWidget = new QStackedWidget(this);
    setCentralWidget(m_stackedWidget);

    // =============================================================
    // 页面 0：登录页
    // =============================================================
    m_loginPage = new LoginPage;
    m_stackedWidget->addWidget(m_loginPage);

    // =============================================================
    // 页面 1：首页
    // =============================================================
    auto* homePage = new QWidget;
    auto* homeRoot = new QHBoxLayout(homePage);
    homeRoot->setContentsMargins(0, 0, 0, 0);
    homeRoot->setSpacing(0);

    // 左区——品牌展示
    auto* homeLeft = new QWidget;
    homeLeft->setObjectName("homeLeft");
    homeLeft->setStyleSheet(
        "#homeLeft { background: #1976D2; }"
        "QLabel { color: white; }"
    );
    auto* leftLay = new QVBoxLayout(homeLeft);
    leftLay->setAlignment(Qt::AlignCenter);

    auto* brandTitle = new QLabel("学生工作办公室管理系统");
    brandTitle->setStyleSheet("font-size: 26px; font-weight: bold;");
    brandTitle->setAlignment(Qt::AlignCenter);

    auto* brandSub = new QLabel("高效 · 便捷 · 可靠");
    brandSub->setStyleSheet("font-size: 14px; margin-top: 8px;");
    brandSub->setAlignment(Qt::AlignCenter);

    leftLay->addWidget(brandTitle);
    leftLay->addWidget(brandSub);

    // 右区——功能按钮
    auto* homeRight = new QWidget;
    homeRight->setObjectName("homeRight");
    homeRight->setStyleSheet("#homeRight { background: #F5F5F5; }");
    auto* rightLay = new QVBoxLayout(homeRight);
    rightLay->setAlignment(Qt::AlignCenter);

    auto* menuTitle = new QLabel("选择功能");
    menuTitle->setStyleSheet(
        "font-size: 20px; font-weight: bold; color: #424242; "
        "margin-bottom: 24px;"
    );
    menuTitle->setAlignment(Qt::AlignCenter);
    rightLay->addWidget(menuTitle);

    auto makeMenuBtn = [](const QString& text, bool enabled) {
        auto* btn = new QPushButton(text);
        btn->setFixedSize(220, 52);
        btn->setEnabled(enabled);
        btn->setCursor(enabled ? Qt::PointingHandCursor : Qt::ArrowCursor);
        btn->setStyleSheet("QPushButton { font-size: 16px; font-weight: bold; }");
        return btn;
    };

    QPushButton* btnSchedule = makeMenuBtn("排班管理", true);
    QPushButton* btnImport   = makeMenuBtn("数据导入", true);
    QPushButton* btnExport   = makeMenuBtn("报表导出", true);
    m_btnUsers               = makeMenuBtn("用户管理", true);

    m_btnUsers->setVisible(false);

    rightLay->addWidget(btnSchedule, 0, Qt::AlignCenter);
    rightLay->addSpacing(12);
    rightLay->addWidget(btnImport, 0, Qt::AlignCenter);
    rightLay->addSpacing(12);
    rightLay->addWidget(btnExport, 0, Qt::AlignCenter);
    rightLay->addSpacing(12);
    rightLay->addWidget(m_btnUsers, 0, Qt::AlignCenter);

    // 退出系统按钮
    rightLay->addSpacing(24);
    auto* btnQuit = makeMenuBtn("退出系统", true);
    btnQuit->setStyleSheet(
        "QPushButton { font-size: 16px; font-weight: bold; "
        "background: #E0E0E0; color: #424242; }"
        "QPushButton:hover { background: #BDBDBD; }"
    );
    connect(btnQuit, &QPushButton::clicked, this, &QWidget::close);
    rightLay->addWidget(btnQuit, 0, Qt::AlignCenter);

    homeRoot->addWidget(homeLeft, 4);
    homeRoot->addWidget(homeRight, 6);

    m_stackedWidget->addWidget(homePage); // index 1

    // =============================================================
    // 页面 2：排班工作区
    // =============================================================
    m_schedulerView = new SchedulerView;
    m_stackedWidget->addWidget(m_schedulerView); // index 2

    // =============================================================
    // 页面 3：用户信息
    // =============================================================
    m_stackedWidget->addWidget(new QWidget); // 占位，登录后替换

    // =============================================================
    // 页面 4：系统设置
    // =============================================================
    auto* settingsPage = new SettingsPage;
    m_stackedWidget->addWidget(settingsPage);
    connect(settingsPage, &SettingsPage::backRequested, this, &MainWindow::showHome);

    // =============================================================
    // 页面 5：用户管理
    // =============================================================
    m_userMgmtPage = new UserManagementPage(m_currentRole);
    m_stackedWidget->addWidget(m_userMgmtPage);
    connect(m_userMgmtPage, &UserManagementPage::backRequested, this, &MainWindow::showHome);

    // =============================================================
    // 工具栏
    // =============================================================
    QToolBar* toolbar = addToolBar("导航");
    m_backAction      = toolbar->addAction("← 返回首页");
    m_backAction->setVisible(false);
    toolbar->setMovable(false);

    // 右上角用户按钮
    auto* spacer = new QWidget;
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    toolbar->addWidget(spacer);
    m_avatarBtn = new QPushButton("用户");
    m_avatarBtn->setFixedWidth(60);
    m_avatarBtn->setCursor(Qt::PointingHandCursor);
    m_avatarBtn->setEnabled(false);
    m_avatarBtn->setStyleSheet(
        "QPushButton { font-size: 13px; color: #424242; border-radius: 18px; "
        "background: #E0E0E0; border: none; }"
        "QPushButton:hover { background: #BDBDBD; }"
        "QPushButton:disabled { background: #F5F5F5; color: #BDBDBD; }"
    );

    connect(m_avatarBtn, &QPushButton::clicked, this, [this]() {
        auto* old = m_stackedWidget->widget(3);
        m_stackedWidget->removeWidget(old);
        delete old;
        auto* profile = new UserProfilePage(m_currentUserId);
        m_stackedWidget->insertWidget(3, profile);
        connect(profile, &UserProfilePage::backRequested, this, &MainWindow::showHome);
        connect(profile, &UserProfilePage::logoutRequested, this, &MainWindow::onLogout);
        m_stackedWidget->setCurrentIndex(3);
    });
    toolbar->addWidget(m_avatarBtn);

    // =============================================================
    // 状态栏——右下角设置入口
    // =============================================================
    m_settingsBtn = new QPushButton("⚙ 设置");
    m_settingsBtn->setCursor(Qt::PointingHandCursor);
    m_settingsBtn->setEnabled(false);
    m_settingsBtn->setStyleSheet(
        "QPushButton { font-size: 13px; color: #757575; border: none; "
        "background: transparent; padding: 4px 8px; }"
        "QPushButton:hover { background: #E0E0E0; }"
        "QPushButton:disabled { color: #BDBDBD; }"
    );
    connect(m_settingsBtn, &QPushButton::clicked, this, [this]() {
        m_stackedWidget->setCurrentIndex(4);
    });
    statusBar()->addPermanentWidget(m_settingsBtn);

    // =============================================================
    // 登录成功后启用按钮
    // =============================================================
    connect(m_loginPage, &LoginPage::loginSuccess, this, [this](int userId, QString role) {
        m_currentUserId = userId;
        m_currentRole   = role;
        m_schedulerView->setUserId(userId); // 排班区审计日志使用真实用户
        m_avatarBtn->setEnabled(true);
        m_settingsBtn->setEnabled(true);
        m_btnUsers->setVisible(role == "admin");
        m_userMgmtPage->setCurrentRole(role);
        showHome();
    });

    // =============================================================
    // 信号连接
    // =============================================================

    // =============================================================
    // 排班页面
    // =============================================================
    connect(btnSchedule, &QPushButton::clicked, this, &MainWindow::showScheduler);
    connect(m_schedulerView, &SchedulerView::cellClicked, this, [this](int slotId) {
        SlotDetailDialog dlg(slotId, m_schedulerView->currentWeek(), this);
        if (dlg.exec() == QDialog::Accepted) {
            int studentId = dlg.selectedStudentId();
            if (studentId > 0) {
                AssignmentDAO assignDao;
                assignDao.assign(slotId, studentId, m_currentUserId);
                AuditDAO::log(
                    m_currentUserId, "INSERT", "duty_assignments", slotId, "", QString::number(studentId)
                );
                m_schedulerView->refresh();
            }
        }
    });
    connect(m_schedulerView, &SchedulerView::addStudentRequested, this, [this]() {
        StudentEditDialog dlg(this);
        if (dlg.exec() == QDialog::Accepted) {
            Student stu = dlg.editedStudent();
            if (stu.isValid()) {
                StudentDAO stuDao;
                int newId = stuDao.insert(stu);
                AuditDAO::log(m_currentUserId, "INSERT", "students", newId, "", stu.name);
                m_schedulerView->refresh();
            }
        }
    });
    connect(m_backAction, &QAction::triggered, this, &MainWindow::showHome);

    // =============================================================
    // 导入窗口
    // =============================================================
    connect(btnImport, &QPushButton::clicked, this, [this]() {
        ImportDialog dlg(this);
        dlg.exec();
        m_schedulerView->refresh();
    });

    // =============================================================
    // 导出窗口
    // =============================================================
    connect(btnExport, &QPushButton::clicked, this, [this]() {
        ExportDialog dlg(this);
        dlg.exec();
    });

    // =============================================================
    // 用户管理界面
    // =============================================================
    connect(m_btnUsers, &QPushButton::clicked, this, [this]() {
        m_stackedWidget->setCurrentIndex(5);
    });

    // =============================================================
    // 启动显示登录页
    // =============================================================
    m_stackedWidget->setCurrentIndex(0);

    // 延迟检测数据库连接：配置错误时给出明确提示，而不是登录时才报"用户名或密码错误"
    QTimer::singleShot(200, this, [this]() {
        if (!ConnectionPool::instance()->initialize()) {
            QMessageBox::warning(
                this, "数据库连接失败",
                QString("无法连接 MySQL 数据库。\n请检查程序目录下的 config.ini 配置是否正确。\n\n配置文件：%1")
                    .arg(DbConfig::iniPath())
            );
        }
    });
}

void MainWindow::showHome()
{
    m_stackedWidget->setCurrentIndex(1);
    m_backAction->setVisible(false);
}

void MainWindow::showScheduler()
{
    m_stackedWidget->setCurrentIndex(2);
    m_backAction->setVisible(true);
}

void MainWindow::onLogout()
{
    if (QMessageBox::question(this, "退出登录", "确定要退出登录吗？") != QMessageBox::Yes)
        return;

    m_currentUserId = 0;
    m_currentRole.clear();
    m_schedulerView->setUserId(0);
    m_backAction->setVisible(false);
    m_avatarBtn->setEnabled(false);
    m_settingsBtn->setEnabled(false);
    m_btnUsers->setVisible(false);
    m_userMgmtPage->setCurrentRole(QString());
    m_loginPage->reset();
    m_stackedWidget->setCurrentIndex(0);
}
