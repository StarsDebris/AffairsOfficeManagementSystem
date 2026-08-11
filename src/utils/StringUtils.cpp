#include "StringUtils.h"

QString StringUtils::trim(const QString& str)
{
    return str.trimmed();
}

QString StringUtils::removeBom(const QString& str)
{
    // UTF-8 BOM = EF BB BF（3 字节），Excel 导出的 CSV 开头经常带这个
    if (str.startsWith("\xEF\xBB\xBF"))
        return str.mid(3);
    return str;
}

QString StringUtils::unescapeCsv(const QString& field)
{
    QString s = field;
    // 去掉首尾引号（Excel 导出含逗号的字段会加引号包裹）
    if (s.startsWith("\"") && s.endsWith("\""))
        s = s.mid(1, s.size() - 2);
    // CSV 内部转义：两个连续引号 = 一个引号
    s.replace("\"\"", "\"");
    return s;
}

bool StringUtils::isBlank(const QString& str)
{
    return str.trimmed().isEmpty();
}
