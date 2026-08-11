// =================================================================
// Course.h —— 课程实体（核心数据结构）
// =================================================================
// 包含：
// - parseWeeks()：  将 weekPattern 解析为周号集合
// - hasWeek(w)：    判断第 w 周是否有课（★ 两级过滤的 C++ 侧精确判断）
// - conflictsWith()：判断课程是否与指定时段冲突（★ 排班核心算法）
//
// weekStart/End 和 weekPattern 并存的原因：
//   weekStart/End → SQL 的 WHERE week_start<=w AND week_end>=w 粗筛
//   weekPattern    → C++ hasWeek() 精确排除不连续周 {1,2,3,4,5,6,8,...,15}
// =================================================================

#pragma once
#include <QSet>
#include <QString>
#include <QStringList>

struct Course {
    int id        = 0;
    int studentId = 0;          // 外键 → students.id
    QString courseCode;         // 课程号（可选）
    QString courseName;         // 课程名（必填）
    QString teacher;            // 教师名（可选）
    int dayOfWeek   = 0;        // 星期 1=周一..7=周日
    int startPeriod = 0;        // 开始节次 1-12
    int endPeriod   = 0;        // 结束节次 1-12
    int weekStart   = 0;        // 整体起始周——SQL 粗筛用
    int weekEnd     = 0;        // 整体结束周——SQL 粗筛用
    QString weekPattern;        // 原始周模式 "1-6,8-15"——C++ 精确判断用
    QString location;           // 上课地点（可选）

    /// 数据合法性：至少要有学生归属+课程名+合法星期+合法节次区间
    bool isValid() const
    {
        return studentId > 0 && !courseName.isEmpty() && dayOfWeek >= 1 && dayOfWeek <= 7 &&
               startPeriod > 0 && endPeriod >= startPeriod;
    }

    /// 将 weekPattern 解析为 QSet<int>（去重，哈希表存储）
    /// - weekPattern 非空 → 按逗号/短横线解析
    /// - weekPattern 为空 → 用 weekStart..weekEnd 连续区间填充
    QSet<int> parseWeeks() const
    {
        QSet<int> weeks;
        if (weekPattern.isEmpty()) {
            for (int w = weekStart; w <= weekEnd; ++w)
                weeks.insert(w);
            return weeks;
        }
        QStringList parts = weekPattern.split(",", Qt::SkipEmptyParts);
        for (const auto& part : parts) {
            QString trimmed = part.trimmed();
            int dash        = trimmed.indexOf('-');
            if (dash > 0) {                              // 区间 "1-6"
                int from = trimmed.left(dash).toInt();
                int to   = trimmed.mid(dash + 1).toInt();
                for (int w = from; w <= to; ++w)
                    weeks.insert(w);
            } else {                                     // 单值 "5"
                bool ok;
                int w = trimmed.toInt(&ok);
                if (ok && w > 0)
                    weeks.insert(w);
            }
        }
        return weeks;
    }

    /// ★ 两级过滤的第二级：判断指定周号是否真有课
    /// - weekPattern 为空 → 用 weekStart/End 粗筛（连续课）
    /// - weekPattern 非空 → 精确解析后查 contains
    bool hasWeek(int week) const
    {
        if (weekPattern.isEmpty())
            return week >= weekStart && week <= weekEnd;
        return parseWeeks().contains(week);
    }

    /// ★ 排班核心：判断此课程是否与指定值班时段冲突
    /// @param day   星期 (1-7)
    /// @param start 值班开始节次
    /// @param end   值班结束节次
    /// @param week  第几周
    /// @return 时间重叠且该周有课时返回 true
    bool conflictsWith(int day, int start, int end, int week) const
    {
        if (dayOfWeek != day)
            return false;                          // 星期不同 → 不冲突
        if (!hasWeek(week))
            return false;                          // 这周不上课 → 不冲突
        return startPeriod < end && endPeriod > start;  // 时间段重叠：画区间图理解
    }
};
