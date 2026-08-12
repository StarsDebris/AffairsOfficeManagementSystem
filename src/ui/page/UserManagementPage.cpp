#include "UserManagementPage.h"
#include "database/UserDAO.h"
#include "models/User.h"
#include "ui/dialogs/UserEditDialog.h"
#include "utils/PasswordUtils.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>

UserManagementPage::UserManagementPage(const QString& currentRole, QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setAlignment(Qt::AlignCenter);

    auto* card = new QWidget;
    card->setObjectName("userMgmtCard");
    card->setFixedWidth(420);
    card->setStyleSheet(
        "#userMgmtCard { background: white; border-radius: 8px; "
        "border: 1px solid #E0E0E0; padding: 24px; }"
    );
    auto* layout = new QVBoxLayout(card);
    layout->setSpacing(16);

    auto* title = new QLabel("用户管理");
    title->setStyleSheet("font-size: 20px; font-weight: bold; color: #212121;");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    m_statusLabel = new QLabel;
    m_statusLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_statusLabel);

    m_userList = new QListWidget;
    layout->addWidget(m_userList);

    auto* btnRow  = new QHBoxLayout;
    auto* backBtn = new QPushButton("返回");
    backBtn->setStyleSheet(
        "QPushButton { background: #E0E0E0; color: #424242; }"
        "QPushButton:hover { background: #BDBDBD; }"
    );
    m_addBtn  = new QPushButton("添加用户");
    m_editBtn = new QPushButton("编辑用户");
    btnRow->addWidget(backBtn);
    btnRow->addWidget(m_editBtn);
    btnRow->addWidget(m_addBtn);
    layout->addLayout(btnRow);
    root->addWidget(card);

    connect(m_addBtn, &QPushButton::clicked, this, &UserManagementPage::onAddUser);
    connect(m_editBtn, &QPushButton::clicked, this, &UserManagementPage::onEditUser);
    connect(backBtn, &QPushButton::clicked, this, &UserManagementPage::backRequested);

    reload();
    setCurrentRole(currentRole);
}

void UserManagementPage::setCurrentRole(const QString& role)
{
    m_currentRole        = role;
    const bool isAdmin   = (m_currentRole == "admin");
    m_addBtn->setEnabled(isAdmin);
    m_editBtn->setEnabled(isAdmin);
    m_statusLabel->setStyleSheet(QString());
    m_statusLabel->setText(isAdmin ? QString() : "仅管理员可用");
}

void UserManagementPage::onAddUser()
{
    UserEditDialog dlg(this, User{});
    if (dlg.exec() != QDialog::Accepted)
        return;

    const int id = UserDAO::insert(dlg.username(), PasswordUtils::hash(dlg.password()), dlg.role());

    if (id < 0) {
        m_statusLabel->setStyleSheet("color: #E53935;");
        m_statusLabel->setText("用户名已存在或添加失败");
    } else {
        m_statusLabel->setStyleSheet("color: #43A047;");
        m_statusLabel->setText("用户添加成功");
    }

    reload();
}

void UserManagementPage::onEditUser()
{
    const int row = m_userList->currentRow();
    if (row < 0 || row >= m_users.size())
        return;

    User user = m_users.at(row);
    UserEditDialog dlg(this, user);
    if (dlg.exec() != QDialog::Accepted)
        return;

    if (!dlg.password().isEmpty())
        UserDAO::updatePassword(user.id, PasswordUtils::hash(dlg.password()));

    reload();
}

void UserManagementPage::reload()
{
    m_users = UserDAO::all();
    m_userList->clear();
    for (const User& u : m_users)
        m_userList->addItem(u.username);
}
