#pragma once
#include "models/User.h"

#include <QVector>

class UserDAO {
public:
    static User getByCredentials(const QString& username, const QString& passwordHash);
    static int insert(const QString& username, const QString& passwordHash, const QString& role);
    static bool verifyPassword(int id, const QString& passwordHash);
    static bool updatePassword(int id, const QString& passwordHash);
    static QVector<User> all();
    static User getById(int id);
};