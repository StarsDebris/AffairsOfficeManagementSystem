#include "UserEditDialog.h"
#include "utils/Constants.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QVBoxLayout>

UserEditDialog::UserEditDialog(QWidget* parent, User user) : QDialog(parent)
{
    auto* layout     = new QVBoxLayout(this);
    auto* form       = new QFormLayout();
    auto* btn_layout = new QHBoxLayout();

    form->addRow("用户名：", m_usernameEdit = new QLineEdit(this));
    form->addRow("密码：", m_passwordEdit = new QLineEdit(this));
    form->addRow("再次确认：", m_confirmEdit = new QLineEdit(this));
    form->addRow("权限：", m_roleBox = new QComboBox(this));

    m_user = user;

    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_confirmEdit->setEchoMode(QLineEdit::Password);
    m_roleBox->addItem(Constants::ROLE_ADMIN);
    m_roleBox->addItem(Constants::ROLE_EDITOR);

    if (!m_user.role.isEmpty())
        m_roleBox->setCurrentText(m_user.role);
    if (!m_user.username.isEmpty())
        m_usernameEdit->setText(m_user.username);
    if (m_user.id > 0) {
        m_passwordEdit->setPlaceholderText("留空表示不修改密码");
        m_confirmEdit->setPlaceholderText("留空表示不修改密码");
    }

    m_confirm_btn = new QPushButton("确认");
    m_cancel_btn  = new QPushButton("取消");

    btn_layout->addWidget(m_confirm_btn);
    btn_layout->addWidget(m_cancel_btn);

    layout->addLayout(form);
    layout->addLayout(btn_layout);

    connect(m_confirm_btn, &QPushButton::clicked, this, &UserEditDialog::onAccept);
    connect(m_cancel_btn, &QPushButton::clicked, this, &QDialog::reject);
}

User UserEditDialog::editedUser() const
{
    return m_user;
}

QString UserEditDialog::username()
{
    return m_user.username;
}

QString UserEditDialog::password()
{
    return m_user.password;
}

QString UserEditDialog::role()
{
    return m_user.role;
}

void UserEditDialog::onAccept()
{
    const bool editing = m_user.id > 0;
    const QString name = m_usernameEdit->text().trimmed();
    const QString pass = m_passwordEdit->text();
    const QString conf = m_confirmEdit->text();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "提示", "用户名不能为空");
        return;
    }
    if (!editing && pass.isEmpty()) {
        QMessageBox::warning(this, "提示", "密码不能为空");
        return;
    }
    if (!pass.isEmpty() && pass != conf) {
        QMessageBox::warning(this, "提示", "两次输入的密码不一致");
        return;
    }

    m_user.username = name;
    m_user.role     = m_roleBox->currentText();
    if (!pass.isEmpty())
        m_user.password = pass;

    accept();
}
