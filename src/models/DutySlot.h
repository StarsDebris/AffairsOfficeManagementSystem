// =================================================================
// DutySlot.h —— 值班时段实体
// =================================================================

#pragma once
#include <QString>

struct DutySlot {
    int id          = 0;
    int weekNum     = 0;        // 第几周 1-17
    int dayOfWeek   = 0;        // 星期 1=周一..7=周日
    int startPeriod = 0;        // 开始节次
    int endPeriod   = 0;        // 结束节次
    bool isLocked   = false;    // 是否锁定（锁定后不可修改值班安排）

    /// 数据合法性：周/天/节次在合法范围内，且开始 ≤ 结束
    bool isValid() const {
        return weekNum >= 1 && weekNum <= 17
            && dayOfWeek >= 1 && dayOfWeek <= 7
            && startPeriod > 0 && endPeriod >= startPeriod;
    }

    /// 默认排序：周号 → 星期 → 节次（与值班表展示顺序一致）
    bool operator<(const DutySlot &other) const {
        if (weekNum != other.weekNum) return weekNum < other.weekNum;
        if (dayOfWeek != other.dayOfWeek) return dayOfWeek < other.dayOfWeek;
        return startPeriod < other.startPeriod;
    }
};
