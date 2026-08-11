// =================================================================
// User.h —— 系统用户实体
// =================================================================

#pragma once
#include <QString>
#include <QDateTime>

struct User {
    int id       = 0;
    QString username;
    QString password;   // SHA256 哈希值，不存明文
    QString role;       // "admin"（管理员/全部权限）| "editor"（编辑者/排班操作）
    QDateTime createdAt;
    QDateTime updatedAt;

    bool isAdmin() const { return role == "admin"; }
    bool isValid() const { return !username.isEmpty() && !password.isEmpty(); }
};
