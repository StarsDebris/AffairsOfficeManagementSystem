#pragma once
#include "models/User.h"

#include <QVector>
#include <QWidget>

class QLabel;
class QListWidget;
class QPushButton;

class UserManagementPage : public QWidget {
    Q_OBJECT
public:
    explicit UserManagementPage(const QString& currentRole, QWidget* parent = nullptr);
    void setCurrentRole(const QString& role);

signals:
    void backRequested();

private slots:
    void onAddUser();
    void onEditUser();

private:
    void reload();

    QListWidget* m_userList;
    QPushButton* m_addBtn;
    QPushButton* m_editBtn;
    QLabel* m_statusLabel;
    QVector<User> m_users;
    QString m_currentRole;
};
