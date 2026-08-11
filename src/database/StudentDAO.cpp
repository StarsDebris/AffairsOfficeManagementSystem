// =================================================================
// StudentDAO.cpp —— 学生表 CRUD 实现
// =================================================================

#include "ConnectionGuard.h"
#include "StudentDAO.h"
#include "models/Student.h"

#include <QSqlQuery>

// =================================================================
// getAll() —— 查全部活跃学生
// =================================================================

QList<Student> StudentDAO::getAll() const
{
    QList<Student> result;

    ConnectionGuard guard;
    if (!guard.isValid())
        return result;

    QSqlQuery query(guard.db());
    query.prepare(
        "SELECT id,student_no,name,class_name,phone,is_active "
        "FROM students WHERE is_active = 1 ORDER BY class_name,student_no"
    );

    if (!query.exec())
        return result;

    while (query.next()) {
        Student s;
        s.id        = query.value(0).toInt();
        s.studentNo = query.value(1).toString();
        s.name      = query.value(2).toString();
        s.className = query.value(3).toString();
        s.phone     = query.value(4).toString();
        s.isActive  = query.value(5).toBool();
        result.append(s);
    }

    return result;
}

// =================================================================
// getById() —— 按主键查一个学生
// =================================================================

Student StudentDAO::getById(int id) const
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return {};

    QSqlQuery query(guard.db());
    query.prepare(
        "SELECT id,student_no,name,class_name,phone,is_active "
        "FROM students WHERE id = ? AND is_active = 1"
    );
    query.addBindValue(id);

    if (!query.exec())
        return {};
    if (!query.next())
        return {};  // 未找到匹配行

    Student s;
    s.id        = query.value(0).toInt();
    s.studentNo = query.value(1).toString();
    s.name      = query.value(2).toString();
    s.className = query.value(3).toString();
    s.phone     = query.value(4).toString();
    s.isActive  = query.value(5).toBool();

    return s;
}

// =================================================================
// getByStudentNo() —— 按学号查一个学生
// =================================================================

Student StudentDAO::getByStudentNo(const QString& studentNo) const
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return {};

    QSqlQuery query(guard.db());
    query.prepare(
        "SELECT id,student_no,name,class_name,phone,is_active "
        "FROM students WHERE student_no = :no AND is_active = 1"
    );
    query.bindValue(":no", studentNo);

    if (!query.exec())
        return {};
    if (!query.next())
        return {};

    Student s;
    s.id        = query.value(0).toInt();
    s.studentNo = query.value(1).toString();
    s.name      = query.value(2).toString();
    s.className = query.value(3).toString();
    s.phone     = query.value(4).toString();
    s.isActive  = query.value(5).toBool();

    return s;
}

// =================================================================
// insert() —— 插入新学生
// =================================================================

int StudentDAO::insert(const Student& s)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return -1;

    QSqlQuery query(guard.db());
    query.prepare("INSERT IGNORE INTO students (student_no,name,class_name,phone) VALUES(?,?,?,?)");
    query.addBindValue(s.studentNo);
    query.addBindValue(s.name);
    query.addBindValue(s.className);
    query.addBindValue(s.phone);

    if (!query.exec())
        return -1;

    // lastInsertId() 返回此连接上最近 INSERT 的自增 ID，不同连接互不干扰
    return query.lastInsertId().toInt();
}

// =================================================================
// update() —— 按主键更新学生信息
// =================================================================

bool StudentDAO::update(const Student& s)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare("UPDATE students SET name=?,class_name=?,phone=? WHERE id=?");
    query.addBindValue(s.name);
    query.addBindValue(s.className);
    query.addBindValue(s.phone);
    query.addBindValue(s.id);  // WHERE 匹配主键——id 不可变，学号可变

    return query.exec();
}

// =================================================================
// remove() —— 软删除：标记 is_active=0，不真删行
// =================================================================
// 原因：历史值班记录（duty_assignments）的外键指向 students(id)，
// 真删会导致 ON DELETE CASCADE 或外键约束错误

bool StudentDAO::remove(int id)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare("UPDATE students SET is_active = 0 WHERE id = ?");
    query.addBindValue(id);

    return query.exec();
}
