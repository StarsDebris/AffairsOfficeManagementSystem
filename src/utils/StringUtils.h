#pragma once
#include <QString>
#include <QStringList>

class StringUtils {
public:
    // 去首尾空格
    static QString trim(const QString& str);
    // 去 UTF-8 BOM 头（\xEF\xBB\xBF）
    static QString removeBom(const QString& str);
    // 去 CSV 字段的首尾引号
    static QString unescapeCsv(const QString& field);
    /// 解析一行 CSV：支持引号包裹字段、字段内逗号、双引号转义
    /// 例："张三,\"计算,机1班\",1" → [张三, 计算,机1班, 1]
    static QStringList splitCsvLine(const QString& line);
    // 判断是否空字符串或纯空白
    static bool isBlank(const QString& str);
};
