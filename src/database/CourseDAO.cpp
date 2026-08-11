// =================================================================
// CourseDAO.cpp —— 课程表数据访问实现
// =================================================================

#include "ConnectionGuard.h"
#include "CourseDAO.h"
#include "StudentDAO.h"

#include <QSqlQuery>

// =================================================================
// getByStudent() —— 查某学生的全部课程
// =================================================================

QList<Course> CourseDAO::getByStudent(int studentId) const
{
    QList<Course> result;

    ConnectionGuard guard;
    if (!guard.isValid())
        return result;

    QSqlQuery query(guard.db());
    query.prepare(
        "SELECT id,student_id,course_code,course_name,teacher,"
        "day_of_week,start_period,end_period,"
        "week_start,week_end,week_pattern,location "
        "FROM courses WHERE student_id = ?"
    );
    query.addBindValue(studentId);
    if (!query.exec())
        return result;

    while (query.next())
        result.append(mapRow(query));

    return result;
}

// =================================================================
// getByStudentAndWeek() —— 查某学生某周的课程（两级过滤）
// =================================================================

QList<Course> CourseDAO::getByStudentAndWeek(int studentId, int week) const
{
    QList<Course> result;

    ConnectionGuard guard;
    if (!guard.isValid())
        return result;

    QSqlQuery query(guard.db());
    // SQL 用 week_start/end 粗筛，C++ 用 hasWeek() 精确过滤不连续周
    query.prepare(
        "SELECT id,student_id,course_code,course_name,teacher,"
        "day_of_week,start_period,end_period,"
        "week_start,week_end,week_pattern,location "
        "FROM courses "
        "WHERE student_id = ? AND week_start <= ? AND week_end >= ?"
    );
    query.addBindValue(studentId);
    query.addBindValue(week);
    query.addBindValue(week);
    if (!query.exec())
        return result;

    while (query.next()) {
        Course c = mapRow(query);
        if (c.hasWeek(week))                         // 第二级：精确过滤
            result.append(c);
    }

    return result;
}

// =================================================================
// getBySlot() —— 查某一时段内所有课程（排班冲突检测的 SQL 层）
// =================================================================
// 时间段重叠条件：course.startPeriod < duty.endPeriod
//               AND course.endPeriod > duty.startPeriod

QList<Course> CourseDAO::getBySlot(int dayOfWeek, int startPeriod,
                                    int endPeriod, int week) const
{
    QList<Course> result;

    ConnectionGuard guard;
    if (!guard.isValid())
        return result;

    QSqlQuery query(guard.db());
    query.prepare(
        "SELECT id,student_id,course_code,course_name,teacher,"
        "day_of_week,start_period,end_period,"
        "week_start,week_end,week_pattern,location "
        "FROM courses "
        "WHERE day_of_week = ? "
        "  AND start_period < ? AND end_period > ? "
        "  AND week_start <= ? AND week_end >= ?"
    );
    query.addBindValue(dayOfWeek);
    query.addBindValue(endPeriod);                   // course.start < duty.end
    query.addBindValue(startPeriod);                 // course.end > duty.start
    query.addBindValue(week);
    query.addBindValue(week);
    if (!query.exec())
        return result;

    while (query.next()) {
        Course c = mapRow(query);
        if (c.hasWeek(week))                         // 第二级：精确过滤不连续周
            result.append(c);
    }

    return result;
}

// =================================================================
// insert() —— 插入一门课（11 个字段）
// =================================================================

int CourseDAO::insert(const Course& course)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return -1;

    QSqlQuery query(guard.db());
    query.prepare(
        "INSERT IGNORE INTO courses (student_id, course_code, course_name, teacher, "
        "day_of_week, start_period, end_period, "
        "week_start, week_end, week_pattern, location) "
        "VALUES (?,?,?,?,?,?,?,?,?,?,?)"
    );
    query.addBindValue(course.studentId);
    query.addBindValue(course.courseCode);
    query.addBindValue(course.courseName);
    query.addBindValue(course.teacher);
    query.addBindValue(course.dayOfWeek);
    query.addBindValue(course.startPeriod);
    query.addBindValue(course.endPeriod);
    query.addBindValue(course.weekStart);
    query.addBindValue(course.weekEnd);
    query.addBindValue(course.weekPattern);
    query.addBindValue(course.location);

    if (!query.exec())
        return -1;

    return query.lastInsertId().toInt();
}

// =================================================================
// update() / remove() / deleteByStudent()
// =================================================================

bool CourseDAO::update(const Course& course)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare(
        "UPDATE courses SET student_id=?, course_code=?, course_name=?, "
        "teacher=?, day_of_week=?, start_period=?, end_period=?, "
        "week_start=?, week_end=?, week_pattern=?, location=? "
        "WHERE id=?"
    );
    query.addBindValue(course.studentId);
    query.addBindValue(course.courseCode);
    query.addBindValue(course.courseName);
    query.addBindValue(course.teacher);
    query.addBindValue(course.dayOfWeek);
    query.addBindValue(course.startPeriod);
    query.addBindValue(course.endPeriod);
    query.addBindValue(course.weekStart);
    query.addBindValue(course.weekEnd);
    query.addBindValue(course.weekPattern);
    query.addBindValue(course.location);
    query.addBindValue(course.id);

    return query.exec();
}

bool CourseDAO::remove(int id)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare("DELETE FROM courses WHERE id = ?");
    query.addBindValue(id);

    return query.exec();
}

/// 删除某学生的全部课程——重新导入 CSV 前调用，先清旧课再插新课
bool CourseDAO::deleteByStudent(int studentId)
{
    ConnectionGuard guard;
    if (!guard.isValid())
        return false;

    QSqlQuery query(guard.db());
    query.prepare("DELETE FROM courses WHERE student_id = ?");
    query.addBindValue(studentId);

    return query.exec();
}

// =================================================================
// findFreeStudents() —— ★ 核心：查询某时段空闲的学生 ID
// =================================================================
// 算法：
// 1. getBySlot() 查出冲突课程（已做 SQL 粗筛 + hasWeek 精确两级过滤）
// 2. 从冲突课程中提取"有课"学生 ID → busyStudentIds
// 3. 活跃学生 - 有课学生 = 空闲学生

QList<int> CourseDAO::findFreeStudents(int dayOfWeek, int startPeriod,
                                       int endPeriod, int week) const
{
    QList<int> result;

    // getBySlot 已做两级过滤（SQL 粗筛 + hasWeek 精确），从中提取有课学生
    QList<Course> conflicts = getBySlot(dayOfWeek, startPeriod, endPeriod, week);
    QSet<int> busyStudentIds;
    for (const auto& c : conflicts)
        busyStudentIds.insert(c.studentId);

    // 活跃学生 - 有课学生 = 空闲学生
    StudentDAO studentDao;
    QList<Student> students = studentDao.getAll();
    for (const auto& s : students) {
        if (!busyStudentIds.contains(s.id))
            result.append(s.id);
    }

    return result;
}

// =================================================================
// mapRow() —— 将 QSqlQuery 当前行映射为 Course 对象
// =================================================================
// 作为私有辅助函数，消除 getByStudent / getByStudentAndWeek / getBySlot 中的重复字段赋值代码

Course CourseDAO::mapRow(const QSqlQuery& query) const
{
    Course c;
    c.id          = query.value(0).toInt();
    c.studentId   = query.value(1).toInt();
    c.courseCode  = query.value(2).toString();
    c.courseName  = query.value(3).toString();
    c.teacher     = query.value(4).toString();
    c.dayOfWeek   = query.value(5).toInt();
    c.startPeriod = query.value(6).toInt();
    c.endPeriod   = query.value(7).toInt();
    c.weekStart   = query.value(8).toInt();
    c.weekEnd     = query.value(9).toInt();
    c.weekPattern = query.value(10).toString();
    c.location    = query.value(11).toString();
    return c;
}
