#include "ConnectionGuard.h"
#include "DutySlotDAO.h"

#include <QSqlQuery>

QList<DutySlot> DutySlotDAO::getByWeek(int weekNum)
{

    QList<DutySlot> result;
    ConnectionGuard guard;
    if (!guard.isValid())
        return {};

    QSqlQuery query(guard.db());
    query.prepare("SELECT id,week_num,day_of_week,start_period,end_period,is_locked FROM duty_slots WHERE week_num = ?");
    query.addBindValue(weekNum);

    if (!query.exec())
        return result;

    while (query.next()) {
        result.append(mapRow(query));
    }

    return result;
}

DutySlot DutySlotDAO::getById(int id)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return {};

    QSqlQuery query(guard.db());
    query.prepare("SELECT id,week_num,day_of_week,start_period,end_period,is_locked FROM duty_slots WHERE id = ?");
    query.addBindValue(id);

    if (!query.exec())
        return {};
    if (!query.next())
        return {};

    return mapRow(query);
}

int DutySlotDAO::insert(const DutySlot& slot)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return -1;

    QSqlQuery query(guard.db());
    query.prepare("INSERT INTO duty_slots (week_num,day_of_week,start_period,end_period,is_locked) VALUES(?,?,?,?,?)");

    query.addBindValue(slot.weekNum);
    query.addBindValue(slot.dayOfWeek);
    query.addBindValue(slot.startPeriod);
    query.addBindValue(slot.endPeriod);
    query.addBindValue(slot.isLocked);

    if (!query.exec())
        return -1;

    return query.lastInsertId().toInt();
}

bool DutySlotDAO::update(const DutySlot& slot)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare("UPDATE duty_slots SET week_num = ?,day_of_week = ?,start_period = ?,end_period = ?,is_locked = ? WHERE id = ?");
    query.addBindValue(slot.weekNum);
    query.addBindValue(slot.dayOfWeek);
    query.addBindValue(slot.startPeriod);
    query.addBindValue(slot.endPeriod);
    query.addBindValue(slot.isLocked);
    query.addBindValue(slot.id);

    return query.exec();
}

bool DutySlotDAO::remove(int id)
{

    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare("DELETE FROM duty_slots WHERE id = ?");
    query.addBindValue(id);

    return query.exec();
}

bool DutySlotDAO::lockSlot(int id)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare("UPDATE duty_slots SET is_locked = ? WHERE id = ?");
    query.addBindValue(1);
    query.addBindValue(id);

    return query.exec();
}

bool DutySlotDAO::unlockSlot(int id)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare("UPDATE duty_slots SET is_locked = ? WHERE id = ?");
    query.addBindValue(0);
    query.addBindValue(id);

    return query.exec();
}

DutySlot DutySlotDAO::mapRow(const QSqlQuery& query) const
{
    DutySlot slot;
    slot.id          = query.value(0).toInt();
    slot.weekNum     = query.value(1).toInt();
    slot.dayOfWeek   = query.value(2).toInt();
    slot.startPeriod = query.value(3).toInt();
    slot.endPeriod   = query.value(4).toInt();
    slot.isLocked    = query.value(5).toInt();

    return slot;
}
