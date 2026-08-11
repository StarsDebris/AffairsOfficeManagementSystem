#include "AuditDAO.h"
#include "ConnectionGuard.h"

#include <QSqlQuery>
bool AuditDAO::log(
    int userId, const QString& action, const QString& tableName, int recordId,
    const QString& oldValue, const QString& newValue
)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare(
        "INSERT INTO audit_log (user_id, action, table_name, record_id, old_value, new_value) "
        "VALUES (?, ?, ?, ?, ?, ?)"
    );

    query.addBindValue(userId);
    query.addBindValue(action);
    query.addBindValue(tableName);
    query.addBindValue(recordId);
    query.addBindValue(oldValue);
    query.addBindValue(newValue);

    return query.exec();
}

QList<QPair<QDateTime, QString>> AuditDAO::getRecent(int limit)
{
    QList<QPair<QDateTime, QString>> result;

    ConnectionGuard guard;
    if (!guard.isValid())
        return result;

    QSqlQuery query(guard.db());
    query.prepare("SELECT created_at, user_id, action, table_name, record_id "
                  "FROM audit_log ORDER BY created_at DESC LIMIT ?");
    query.addBindValue(limit);

    if (!query.exec())
        return result;

    while (query.next()) {
        QDateTime time = query.value(0).toDateTime();
        QString desc   = QString("用户%1 %2 %3.id=%4")
                           .arg(query.value(1).toInt())
                           .arg(query.value(2).toString())
                           .arg(query.value(3).toString())
                           .arg(query.value(4).toInt());
        result.append({time, desc});
    }

    return result;
}
