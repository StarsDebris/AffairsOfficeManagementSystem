#include "UserDAO.h"
#include "database/ConnectionGuard.h"
#include "models/User.h"

#include <QSqlQuery>

User UserDAO::getByCredentials(const QString& username, const QString& passwordHash)
{
    User user;
    ConnectionGuard guard;
    if (!guard.isValid())
        return {};

    QSqlQuery query(guard.db());
    query.prepare("SELECT id, username, password, role FROM users WHERE username = ? AND password = ?");
    query.addBindValue(username);
    query.addBindValue(passwordHash);

    if (!query.exec())
        return {};
    if (!query.next())
        return {};

    user.id       = query.value(0).toInt();
    user.username = query.value(1).toString();
    user.password = query.value(2).toString();
    user.role     = query.value(3).toString();

    return user;
}

int UserDAO::insert(const QString& username, const QString& passwordHash, const QString& role)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return -1;

    QSqlQuery query(guard.db());
    query.prepare("INSERT INTO users (username,password,role) VALUES (?,?,?)");
    query.addBindValue(username);
    query.addBindValue(passwordHash);
    query.addBindValue(role);

    // username 有 UNIQUE 约束，重复时 exec 失败
    if (!query.exec())
        return -1;
    return query.lastInsertId().toInt();
}

bool UserDAO::verifyPassword(int id, const QString& passwordHash)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare("SELECT id FROM users WHERE id = ? AND password = ?");
    query.addBindValue(id);
    query.addBindValue(passwordHash);

    return query.exec() && query.next();
}

bool UserDAO::updatePassword(int id, const QString& passwordHash)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare("UPDATE users SET password = ? WHERE id = ?");
    query.addBindValue(passwordHash);
    query.addBindValue(id);

    return query.exec();
}

QVector<User> UserDAO::all()
{
    QVector<User> users;
    ConnectionGuard guard;
    if (!guard.isValid())
        return users;

    QSqlQuery query(guard.db());
    query.prepare("SELECT id,username,role FROM users ORDER BY id");
    if (!query.exec())
        return users;

    while (query.next()) {
        User u;

        u.id       = query.value(0).toInt();
        u.username = query.value(1).toString();
        u.role     = query.value(2).toString();
        users.append(u);
    }

    return users;
}

User UserDAO::getById(int id)
{
    User user;
    ConnectionGuard guard;
    if (!guard.isValid())
        return {};

    QSqlQuery query(guard.db());
    query.prepare("SELECT id,username,password,role FROM users WHERE id = ?");
    query.addBindValue(id);
    if (!query.exec() || !query.next())
        return {};

    user.id       = query.value(0).toInt();
    user.username = query.value(1).toString();
    user.password = query.value(2).toString();
    user.role     = query.value(3).toString();

    return user;
}
