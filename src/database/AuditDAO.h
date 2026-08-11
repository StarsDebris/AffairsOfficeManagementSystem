#pragma once

#include <QDateTime>
#include <QString>

class AuditDAO {
public:
    /// 记录一条操作：
    /// action 填 "INSERT" "UPDATE" "DELETE"，tableName 填 "duty_assignments" "students" 等
    static bool
    log(int userId, const QString& action, const QString& tableName, int recordId,
        const QString& oldValue, const QString& newValue);

    // 查最近 N 条日志
    static QList<QPair<QDateTime, QString>> getRecent(int limit = 50);
};