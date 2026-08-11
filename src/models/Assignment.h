// =================================================================
// Assignment.h —— 值班分配实体（含乐观锁版本号）
// =================================================================

#pragma once
#include <QString>
#include <QDateTime>

struct Assignment {
    int id          = 0;
    int dutySlotId  = 0;        // 外键 → duty_slots.id
    int studentId   = 0;        // 外键 → students.id
    int assignedBy  = 0;        // 安排人 → users.id
    QDateTime assignedAt;       // 安排时间
    int version     = 1;        // ★ 乐观锁版本号——UPDATE 时 WHERE id=? AND version=? 检测冲突

    // 非数据库字段（JOIN 查询填充，供 UI 显示）
    QString studentName;
    QString studentNo;
    QString className;
    QString assignerName;

    bool isValid() const {
        return dutySlotId > 0 && studentId > 0;
    }
};
