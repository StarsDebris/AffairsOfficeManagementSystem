// =================================================================
// AssignmentDAO.h —— 值班分配数据访问对象（含乐观锁）
// =================================================================
// 设计要点：
// - assign() 使用 INSERT ON DUPLICATE KEY UPDATE，依赖 uk_assign 唯一键
// - reassign() 使用乐观锁（WHERE version=?），numRowsAffected()==0 即并发冲突
// - 查询方法通过 JOIN students 填充 Assignment 的非数据库字段（姓名/学号/班级）
// =================================================================

#pragma once

#include "models/Assignment.h"

#include <QList>
#include <QSqlQuery>

class AssignmentDAO {
public:
    /// 查某个时段的所有分配（JOIN students 获取学生姓名/学号/班级）
    QList<Assignment> getBySlot(int dutySlotId);

    /// 查某周所有分配（三重 JOIN：duty_assignments → duty_slots → students）
    QList<Assignment> getByWeek(int weekNum);

    /// 分配学生到时段——若同一学生+时段已存在则覆盖（ON DUPLICATE KEY UPDATE）
    /// @return 执行成功返回 true，数据库错误返回 false
    bool assign(int dutySlotId, int studentId, int assignedBy);

    /// 换人（★ 乐观锁）
    /// @param expectedVersion 调用者通过 getBySlot/getByWeek 获取的当前版本号
    /// @return numRowsAffected>0 时成功，=0 表示版本冲突（他人已修改）
    bool reassign(int assignmentId, int newStudentId, int expectedVersion);

    /// 删除一条分配记录（硬删除）
    bool remove(int id);

private:
    /// 将 QSqlQuery 当前行映射为 Assignment 对象
    /// 前 6 列来自 duty_assignments 表，后 3 列来自 JOIN students 表
    Assignment mapRow(const QSqlQuery& query) const;
};
