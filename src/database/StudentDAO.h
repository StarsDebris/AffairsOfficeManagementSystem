// =================================================================
// StudentDAO.h —— 学生表数据访问对象
// =================================================================
// - 所有方法通过 ConnectionGuard 获取连接，自动归还
// - remove() 为软删除（SET is_active=0），保留历史值班记录的外键完整性
// =================================================================

#pragma once
#include <QList>
#include "models/Student.h"

class StudentDAO {
public:
    /// 获取所有活跃学生（is_active=1），按班级+学号排序
    QList<Student> getAll() const;

    /// 按主键查询，未找到返回无效 Student（id==0）
    Student getById(int id) const;

    /// 按学号查询，未找到返回无效 Student
    Student getByStudentNo(const QString &studentNo) const;

    /// 插入学生，成功返回新 id，失败返回 -1
    int insert(const Student &s);

    /// 按主键更新 name / class_name / phone
    bool update(const Student &s);

    /// 软删除：将 is_active 置 0，保留物理行
    bool remove(int id);
};
