// =================================================================
// Student.h —— 学生实体（纯数据结构，无业务逻辑）
// =================================================================

#pragma once
#include <QString>
#include <QDateTime>

struct Student {
    int id          = 0;
    QString studentNo;      // 学号（唯一标识）
    QString name;           // 姓名
    QString className;      // 班级
    QString phone;          // 联系电话（可选）
    bool isActive   = true; // 是否活跃（false = 不参与排班）
    QDateTime createdAt;
    QDateTime updatedAt;

    /// 学号和姓名必须非空才认为数据有效
    bool isValid() const {
        return !studentNo.isEmpty() && !name.isEmpty();
    }

    /// 默认排序：先按班级、再按学号
    bool operator<(const Student &other) const {
        if (className != other.className)
            return className < other.className;
        return studentNo < other.studentNo;
    }
};
