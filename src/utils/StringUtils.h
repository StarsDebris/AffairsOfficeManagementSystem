#pragma once
#include <QString>

class StringUtils {
public:
    // 去首尾空格
    static QString trim(const QString& str);
    // 去 UTF-8 BOM 头（\xEF\xBB\xBF）
    static QString removeBom(const QString& str);
    // 去 CSV 字段的首尾引号
    static QString unescapeCsv(const QString& field);
    // 判断是否空字符串或纯空白
    static bool isBlank(const QString& str);
};