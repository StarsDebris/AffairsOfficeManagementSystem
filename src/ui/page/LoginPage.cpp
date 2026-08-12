#include "LoginPage.h"
#include "database/UserDAO.h"
#include "models/User.h"

#include <QApplication>
#include <QCryptographicHash>
#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

LoginPage::LoginPage(QWidget* parent) : QWidget(parent)
{
    auto* root = new QHBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // ======== 左区：品牌展示区 ========
    auto* leftWidget = new QWidget;
    leftWidget->setObjectName("loginLeft");
    leftWidget->setStyleSheet(
        "#loginLeft { background: #1976D2; }"
        "QLabel { color: white; }"
    );
    auto* leftLayout = new QVBoxLayout(leftWidget);
    leftLayout->setAlignment(Qt::AlignCenter);

    auto* brandTitle = new QLabel("学生工作办公室管理系统");
    brandTitle->setStyleSheet("font-size: 28px; font-weight: bold;");
    brandTitle->setAlignment(Qt::AlignCenter);

    auto* brandSub = new QLabel("高效 · 便捷 · 可靠");
    brandSub->setStyleSheet("font-size: 14px; opacity: 0.8; margin-top: 12px;");
    brandSub->setAlignment(Qt::AlignCenter);

    leftLayout->addWidget(brandTitle);
    leftLayout->addWidget(brandSub);

    // ======== 右区：登录表单 ========
    auto* rightWidget = new QWidget;
    rightWidget->setStyleSheet("background: white;");
    auto* rightLayout = new QVBoxLayout(rightWidget);
    rightLayout->setAlignment(Qt::AlignCenter);

    auto* formContainer = new QWidget;
    formContainer->setFixedWidth(420);
    formContainer->setStyleSheet("background: white; border-radius: 12px; padding: 36px 32px;");
    // 卡片阴影
    auto* shadow = new QGraphicsDropShadowEffect;
    shadow->setBlurRadius(24);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(0, 0, 0, 40));
    formContainer->setGraphicsEffect(shadow);

    auto* formLayout = new QVBoxLayout(formContainer);
    formLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);

    auto* formTitle = new QLabel("账号登录");
    formTitle->setFixedWidth(300);
    formTitle->setStyleSheet(
        "font-size: 22px; font-weight: bold; color: #212121; "
        "margin-bottom: 24px;"
    );
    formTitle->setAlignment(Qt::AlignCenter);

    m_usernameEdit = new QLineEdit;
    m_usernameEdit->setFixedWidth(300);
    m_usernameEdit->setPlaceholderText("用户名");
    m_usernameEdit->setStyleSheet(
        "QLineEdit { border: 1px solid #D0D0D0; border-radius: 8px; padding: 10px 14px; "
        "font-size: 14px; background: #F8F9FA; margin-bottom: 12px; }"
        "QLineEdit:focus { border-color: #1976D2; }"
    );

    m_passwordEdit = new QLineEdit;
    m_passwordEdit->setFixedWidth(300);
    m_passwordEdit->setPlaceholderText("密码");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setStyleSheet(
        "QLineEdit { border: 1px solid #D0D0D0; border-radius: 8px; padding: 10px 14px; "
        "font-size: 14px; background: #F8F9FA; margin-bottom: 8px; }"
        "QLineEdit:focus { border-color: #1976D2; }"
    );

    m_loginBtn = new QPushButton("登 录");
    m_loginBtn->setFixedWidth(300);
    m_loginBtn->setStyleSheet(
        "QPushButton { background: #1976D2; color: white; border: none; border-radius: 8px; "
        "padding: 10px; font-size: 15px; font-weight: bold; margin-top: 8px; }"
        "QPushButton:hover { background: #1565C0; }"
    );

    m_exitBtn = new QPushButton("退 出");
    m_exitBtn->setFixedWidth(300);
    m_exitBtn->setStyleSheet(
        "QPushButton { background: #E0E0E0; color: #424242; border: none; border-radius: 8px; "
        "padding: 10px; font-size: 15px; font-weight: bold; margin-top: 8px; }"
        "QPushButton:hover { background: #BDBDBD; }"
    );

    m_errorLabel = new QLabel;
    m_errorLabel->setStyleSheet("color: #E53935; font-size: 12px; margin-top: 8px;");
    m_errorLabel->setAlignment(Qt::AlignCenter);

    formLayout->addWidget(formTitle);
    formLayout->addWidget(m_usernameEdit);
    formLayout->addWidget(m_passwordEdit);
    formLayout->addWidget(m_loginBtn);
    formLayout->addWidget(m_exitBtn);
    formLayout->addWidget(m_errorLabel);

    rightLayout->addWidget(formContainer);

    // ======== 两栏拼合 ========
    root->addWidget(leftWidget, 4);
    root->addWidget(rightWidget, 6);

    // 连接
    connect(m_loginBtn, &QPushButton::clicked, this, &LoginPage::onLogin);
    connect(m_exitBtn, &QPushButton::clicked, qApp, &QCoreApplication::quit);
    // 回车键触发登录
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginPage::onLogin);
}

void LoginPage::reset()
{
    m_passwordEdit->clear();
    m_errorLabel->clear();
}

void LoginPage::onLogin()
{
    QByteArray hash =
        QCryptographicHash::hash(m_passwordEdit->text().toUtf8(), QCryptographicHash::Sha256).toHex();

    User user = UserDAO::getByCredentials(m_usernameEdit->text(), hash);
    if (user.isValid()) {
        emit loginSuccess(user.id, user.role);
    } else {
        m_errorLabel->setText("用户名或密码错误");
    }
}
