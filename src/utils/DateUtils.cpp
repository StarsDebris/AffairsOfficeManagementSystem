// =================================================================
// DateUtils.cpp —— 周模式解析与格式化
// =================================================================

#include "DateUtils.h"
#include <QStringList>

namespace DateUtils {

// =================================================================
// parseWeekPattern() —— "1-6,8-15" → {1,2,3,4,5,6,8,...,15}
// =================================================================

QSet<int> parseWeekPattern(const QString &pattern)
{
    QSet<int> weeks;
    if (pattern.isEmpty())
        return weeks;

    // 第一步：按逗号拆分成片段 "1-6", "8-15"
    QStringList parts = pattern.split(",", Qt::SkipEmptyParts);

    for (const auto &part : parts) {
        QString trimmed = part.trimmed();
        int dash = trimmed.indexOf('-');

        if (dash > 0) {
            // 第二步 A：是区间 "1-6" → 提取 from 和 to，逐个插入
            int from = trimmed.left(dash).toInt();
            int to   = trimmed.mid(dash + 1).toInt();
            for (int w = from; w <= to; ++w)
                weeks.insert(w);
        } else {
            // 第二步 B：是单值 "5" → 直接插入
            bool ok;
            int w = trimmed.toInt(&ok);
            if (ok && w > 0)
                weeks.insert(w);
        }
    }
    return weeks;
}

// =================================================================
// minWeek() / maxWeek() —— 提取边界
// =================================================================

int minWeek(const QString &pattern)
{
    auto weeks = parseWeekPattern(pattern);
    if (weeks.isEmpty()) return 1;
    return *std::min_element(weeks.begin(), weeks.end());
}

int maxWeek(const QString &pattern)
{
    auto weeks = parseWeekPattern(pattern);
    if (weeks.isEmpty()) return 17;
    return *std::max_element(weeks.begin(), weeks.end());
}

// =================================================================
// weekMatches() —— O(n) 判断某周是否在模式内
// =================================================================

bool weekMatches(const QString &pattern, int week)
{
    return parseWeekPattern(pattern).contains(week);
}

// =================================================================
// formatWeekPattern() —— 集合 → 紧凑字符串（逆操作）
// =================================================================
// 例：{1,2,3,4,5,6,8,10} → "1-6,8,10"
// 算法：排序后遍历，连续值合并为区间，断开的写到结果

QString formatWeekPattern(const QSet<int> &weeks)
{
    if (weeks.isEmpty()) return {};

    QList<int> sorted = weeks.values();
    std::sort(sorted.begin(), sorted.end());

    QStringList ranges;
    int start = sorted.first();
    int end   = start;

    for (int i = 1; i < sorted.size(); ++i) {
        if (sorted[i] == end + 1) {
            end = sorted[i];                       // 连续 → 扩展当前区间
        } else {
            // 断开 → 输出当前区间
            ranges.append(start == end
                ? QString::number(start)
                : QString("%1-%2").arg(start).arg(end));
            start = end = sorted[i];               // 开始新区间
        }
    }
    // 输出最后一个区间
    ranges.append(start == end
        ? QString::number(start)
        : QString("%1-%2").arg(start).arg(end));

    return ranges.join(",");
}

} // namespace DateUtils
