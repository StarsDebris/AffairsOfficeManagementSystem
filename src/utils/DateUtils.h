#pragma once
#include <QString>
#include <QSet>

/// 周模式工具函数
///
/// 周模式格式示例： "1-6,8-15" 表示第 1~6 周和第 8~15 周（第 7 周无课）
/// - 连续区间用 '-' 连接： "1-6"
/// - 多个区间用 ',' 分隔： "1-6,8-15"
/// - 单个值不包含 '-'：     "5"
///
/// 使用 namespace 而非 class：所有函数均为纯数据转换，无状态
namespace DateUtils {

/// 解析周模式字符串为周号集合
/// @param pattern 如 "1-6,8-15"，空字符串返回空集合
/// @return 去重后的周号集合（无序）
QSet<int> parseWeekPattern(const QString &pattern);

/// 从周模式中提取最小周号
/// @return pattern 为空时返回 1
int minWeek(const QString &pattern);

/// 从周模式中提取最大周号
/// @return pattern 为空时返回 17
int maxWeek(const QString &pattern);

/// 判断指定周号是否在周模式范围内
/// @return pattern 为空时返回 true（认为全部周都有效）
bool weekMatches(const QString &pattern, int week);

/// 将周号集合格式化回紧凑字符串（parseWeekPattern 的逆操作）
/// @param weeks 周号集合
/// @return 如 "1-6,8-15"，空集合返回空字符串
QString formatWeekPattern(const QSet<int> &weeks);

} // namespace DateUtils
