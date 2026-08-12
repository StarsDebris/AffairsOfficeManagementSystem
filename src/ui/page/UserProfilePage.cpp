#include "UserProfilePage.h"
#include "database/UserDAO.h"
#include "utils/PasswordUtils.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

UserProfilePage::UserProfilePage(int userId, QWidget* parent) : QWidget(parent), m_userId(userId)
{
    auto* root = new QVBoxLayout(this);
    root->setAlignment(Qt::AlignCenter);

    auto* card = new QWidget;
    card->setObjectName("profileCard");
    card->setFixedWidth(420);
    card->setStyleSheet(
        "#profileCard { background: white; border-radius: 8px; "
        "border: 1px solid #E0E0E0; padding: 24px; }"
    );
    auto* layout = new QVBoxLayout(card);
    layout->setSpacing(16);

    auto* title = new QLabel("用户信息");
    title->setStyleSheet("font-size: 20px; font-weight: bold; color: #212121;");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    m_usernameLabel = new QLabel;
    m_usernameLabel->setStyleSheet(
        "font-size: 15px; color: #424242; padding: 8px; "
        "background: #F5F5F5; border-radius: 4px;"
    );
    m_usernameLabel->setAlignment(Qt::AlignCenter);
    // 添加用户名显示
    const User user = UserDAO::getById(m_userId);
    m_usernameLabel->setText(user.username.isEmpty() ? "未知用户" : user.username);
    layout->addWidget(m_usernameLabel);

    auto* sep = new QLabel("修改密码");
    sep->setStyleSheet("font-size: 14px; font-weight: bold; color: #757575; margin-top: 8px;");
    layout->addWidget(sep);

    m_oldPwd = new QLineEdit;
    m_oldPwd->setPlaceholderText("当前密码");
    m_oldPwd->setEchoMode(QLineEdit::Password);
    layout->addWidget(m_oldPwd);

    m_newPwd = new QLineEdit;
    m_newPwd->setPlaceholderText("新密码");
    m_newPwd->setEchoMode(QLineEdit::Password);
    layout->addWidget(m_newPwd);

    m_confirmPwd = new QLineEdit;
    m_confirmPwd->setPlaceholderText("确认新密码");
    m_confirmPwd->setEchoMode(QLineEdit::Password);
    layout->addWidget(m_confirmPwd);

    m_statusLabel = new QLabel;
    m_statusLabel->setStyleSheet("font-size: 12px;");
    m_statusLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_statusLabel);

    auto* btnRow  = new QHBoxLayout;
    auto* saveBtn = new QPushButton("保存");
    auto* backBtn = new QPushButton("返回");
    backBtn->setStyleSheet(
        "QPushButton { background: #E0E0E0; color: #424242; }"
        "QPushButton:hover { background: #BDBDBD; }"
    );
    btnRow->addWidget(backBtn);
    btnRow->addWidget(saveBtn);
    layout->addLayout(btnRow);

    auto* logoutBtn = new QPushButton("退出登录");
    logoutBtn->setStyleSheet(
        "QPushButton { background: #FBE9E7; color: #C62828; }"
        "QPushButton:hover { background: #FFCCBC; }"
    );
    layout->addWidget(logoutBtn);

    root->addWidget(card);

    connect(saveBtn, &QPushButton::clicked, this, &UserProfilePage::onChangePassword);
    connect(backBtn, &QPushButton::clicked, this, &UserProfilePage::backRequested);
    connect(logoutBtn, &QPushButton::clicked, this, &UserProfilePage::logoutRequested);
}

void UserProfilePage::onChangePassword()
{
    QString oldPwd = m_oldPwd->text(), newPwd = m_newPwd->text(), confirmPwd = m_confirmPwd->text();

    if (oldPwd.isEmpty() || newPwd.isEmpty()) {
        showMessage({}, "请填写所有密码字段", false);
        return;
    }
    if (newPwd != confirmPwd) {
        showMessage({}, "两次新密码不一致", false);
        return;
    }

    if (!UserDAO::verifyPassword(m_userId, PasswordUtils::hash(oldPwd))) {
        showMessage({}, "当前密码错误", false);
        return;
    }

    showMessage(
        "密码修改成功", "修改失败", UserDAO::updatePassword(m_userId, PasswordUtils::hash(newPwd))
    );

    m_oldPwd->clear();
    m_newPwd->clear();
    m_confirmPwd->clear();
}

void UserProfilePage::showMessage(const QString& text_ok, const QString& text_wrong, bool ok)
{
    m_statusLabel->setStyleSheet(QString("color: %1; font-size: 12px;").arg(ok ? "#43A047" : "#E53935"));
    if (ok) {
        m_statusLabel->setText(text_ok);
    } else {
        m_statusLabel->setText(text_wrong);
    }
}
