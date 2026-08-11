// =================================================================
// AssignmentDAO.cpp —— 值班分配数据访问实现（含乐观锁）
// =================================================================

#include "AssignmentDAO.h"
#include "ConnectionGuard.h"

#include <QSqlQuery>

// =================================================================
// getBySlot() —— 查某个时段的所有分配（JOIN students 获取学生信息）
// =================================================================

QList<Assignment> AssignmentDAO::getBySlot(int dutySlotId)
{
    QList<Assignment> result;

    ConnectionGuard guard;
    if (!guard.isValid())
        return result;

    QSqlQuery query(guard.db());
    query.prepare(
        "SELECT a.id, a.duty_slot_id, a.student_id, a.assigned_by, a.assigned_at, a.version, "
        "       s.student_no, s.name, s.class_name "
        "FROM duty_assignments a "
        "JOIN students s ON a.student_id = s.id "
        "WHERE a.duty_slot_id = ?"
    );
    query.addBindValue(dutySlotId);

    if (!query.exec())
        return result;

    while (query.next())
        result.append(mapRow(query));

    return result;
}

// =================================================================
// getByWeek() —— 查某周所有分配（三重 JOIN）
// =================================================================
// duty_assignments → duty_slots（由 week_num 筛周）→ students（取姓名学号）

QList<Assignment> AssignmentDAO::getByWeek(int weekNum)
{
    QList<Assignment> result;

    ConnectionGuard guard;
    if (!guard.isValid())
        return result;

    QSqlQuery query(guard.db());
    query.prepare(
        "SELECT a.id, a.duty_slot_id, a.student_id, a.assigned_by, a.assigned_at, a.version, "
        "       s.student_no, s.name, s.class_name "
        "FROM duty_assignments a "
        "JOIN duty_slots ds ON a.duty_slot_id = ds.id "
        "JOIN students s ON a.student_id = s.id "
        "WHERE ds.week_num = ?"
    );
    query.addBindValue(weekNum);

    if (!query.exec())
        return result;

    while (query.next())
        result.append(mapRow(query));

    return result;
}

// =================================================================
// assign() —— 分配学生到时段
// =================================================================
// uk_assign(duty_slot_id, student_id) 唯一键保证不重复
// 冲突时 ON DUPLICATE KEY UPDATE 自动转更新，版本号自增

bool AssignmentDAO::assign(int dutySlotId, int studentId, int assignedBy)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare(
        "INSERT INTO duty_assignments (duty_slot_id, student_id, assigned_by, version) "
        "VALUES (?, ?, ?, 1) AS new "
        "ON DUPLICATE KEY UPDATE "
        "  student_id = new.student_id, "
        "  assigned_by = new.assigned_by, "
        "  version = duty_assignments.version + 1"
    );
    query.addBindValue(dutySlotId);
    query.addBindValue(studentId);
    query.addBindValue(assignedBy);

    return query.exec();
}

// =================================================================
// reassign() —— 换人（★ 乐观锁核心）
// =================================================================
// WHERE id=? AND version=? —— 版本不匹配时 numRowsAffected()=0
// 调用者需先通过 getBySlot/getByWeek 获取当前 version 再传入

bool AssignmentDAO::reassign(int assignmentId, int newStudentId, int expectedVersion)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare(
        "UPDATE duty_assignments "
        "SET student_id = ?, version = version + 1 "
        "WHERE id = ? AND version = ?"
    );
    query.addBindValue(newStudentId);
    query.addBindValue(assignmentId);
    query.addBindValue(expectedVersion);

    if (!query.exec())
        return false;

    return query.numRowsAffected() > 0;  // 0 行 = 版本冲突，他人已修改
}

// =================================================================
// remove() —— 删除分配
// =================================================================

bool AssignmentDAO::remove(int id)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare("DELETE FROM duty_assignments WHERE id = ?");
    query.addBindValue(id);

    return query.exec();
}

// =================================================================
// mapRow() —— 将查询结果行映射为 Assignment 对象
// =================================================================
// 前 6 列为 duty_assignments 自身字段，后 3 列为 JOIN students 借来的显示字段

Assignment AssignmentDAO::mapRow(const QSqlQuery& query) const
{
    Assignment a;
    a.id          = query.value(0).toInt();
    a.dutySlotId  = query.value(1).toInt();
    a.studentId   = query.value(2).toInt();
    a.assignedBy  = query.value(3).toInt();
    a.assignedAt  = query.value(4).toDateTime();
    a.version     = query.value(5).toInt();
    // JOIN 借来的学生信息（不在 duty_assignments 表中，只用于 UI 显示）
    a.studentNo   = query.value(6).toString();
    a.studentName = query.value(7).toString();
    a.className   = query.value(8).toString();
    return a;
}
