#pragma once

#include "models/User.h"

#include <QComboBox>
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>

class UserEditDialog : public QDialog {
    Q_OBJECT
public:
    explicit UserEditDialog(QWidget* parent = nullptr, User user = {});

    User editedUser() const;

    QString username();
    QString password();
    QString role();

private slots:
    void onAccept();

private:
    QLineEdit* m_usernameEdit;
    QLineEdit* m_passwordEdit;
    QLineEdit* m_confirmEdit;
    QComboBox* m_roleBox;
    QPushButton* m_confirm_btn;
    QPushButton* m_cancel_btn;
    User m_user;
};