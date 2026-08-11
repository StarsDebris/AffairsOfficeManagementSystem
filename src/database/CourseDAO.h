#pragma once
#include "models/Course.h"

#include <QList>
#include <QSqlQuery>

/// 课程表数据访问对象
/// - findFreeStudents() 使用两级过滤：SQL week_start/end 粗筛 → C++ hasWeek() 精确判断
/// - remove() 为硬删除，deleteByStudent() 用于重新导入时清旧课
class CourseDAO {
public:
    CourseDAO() = default;

    /// 查某学生的全部课程
    QList<Course> getByStudent(int studentId) const;

    /// 查某学生某周的课程（含 hasWeek 精确过滤）
    QList<Course> getByStudentAndWeek(int studentId, int week) const;

    /// 查某一时段内所有课程（用于排班冲突检测）
    /// startPeriod < endPeriod AND endPeriod > startPeriod 为时间段重叠条件
    QList<Course> getBySlot(int dayOfWeek, int startPeriod,
                            int endPeriod, int week) const;

    int  insert(const Course &course);
    bool update(const Course &course);
    bool remove(int id);

    /// 删除某学生的全部课程——重新导入课表前调用
    bool deleteByStudent(int studentId);

    /// ★ 核心：查询某时段空闲的学生 ID
    /// 1. getBySlot() 查出冲突课程（已做两级过滤）
    /// 2. 提取有课学生 → 活跃学生 - 有课学生 = 空闲学生
    QList<int> findFreeStudents(int dayOfWeek, int startPeriod,
                                int endPeriod, int week) const;

private:
    /// 将 QSqlQuery 当前行映射为 Course 对象，消除重复字段赋值代码
    Course mapRow(const QSqlQuery &query) const;
};
