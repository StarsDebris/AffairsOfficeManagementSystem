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

int AuditDAO::count()
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return -1;

    QSqlQuery query(guard.db());
    query.prepare("SELECT COUNT(*) FROM audit_log");
    if (!query.exec())
        return -1;

    if (!query.next())
        return -1;

    return query.value(0).toInt();
}

int AuditDAO::cleanupBefore(const QDateTime& cutoff)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return -1;

    QSqlQuery query(guard.db());
    query.prepare("DELETE FROM audit_log WHERE created_at < ?");
    query.addBindValue(cutoff);
    if (!query.exec())
        return -1;
    return query.numRowsAffected(); // 删除的行数s
}

QList<QPair<QDateTime, QString>> AuditDAO::getRecent(int limit)
{
    QList<QPair<QDateTime, QString>> result;

    ConnectionGuard guard;
    if (!guard.isValid())
        return result;

    QSqlQuery query(guard.db());
    query.prepare(
        "SELECT created_at, user_id, action, table_name, record_id "
        "FROM audit_log ORDER BY created_at DESC LIMIT ?"
    );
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
        result.append({ time, desc });
    }

    return result;
}
