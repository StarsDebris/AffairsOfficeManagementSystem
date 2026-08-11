// =================================================================
// DutySlotDAO.h —— 值班时段数据访问对象
// =================================================================
// 职责：管理值班时段（duty_slots 表）的增删改查和锁定/解锁
// remove() 为硬删除——duty_assignments 外键 ON DELETE CASCADE 自动级联清理
// =================================================================

#pragma once

#include "models/DutySlot.h"

#include <QList>
#include <QSqlQuery>

class DutySlotDAO {
public:
    /// 查某周的全部值班时段
    QList<DutySlot> getByWeek(int weekNum);

    /// 按主键查询，未找到返回无效 DutySlot（id==0）
    DutySlot getById(int id);

    /// 插入新时段，成功返回新 id，失败返回 -1
    int insert(const DutySlot& slot);

    /// 按主键更新时段信息
    bool update(const DutySlot& slot);

    /// 删除时段（外键 CASCADE 自动清理关联的分配记录）
    bool remove(int id);

    /// 锁定时段——锁定后不可修改该时段的排班安排
    bool lockSlot(int id);

    /// 解锁时段
    bool unlockSlot(int id);

private:
    /// 将 QSqlQuery 当前行映射为 DutySlot 对象
    DutySlot mapRow(const QSqlQuery& query) const;
};
