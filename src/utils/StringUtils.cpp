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

QStringList StringUtils::splitCsvLine(const QString& line)
{
    QStringList fields;
    QString cur;
    bool inQuotes = false;

    for (int i = 0; i < line.size(); ++i) {
        const QChar c = line.at(i);
        if (inQuotes) {
            // 引号内：两个连续引号 = 一个引号（转义）；单个引号 = 结束引号状态
            if (c == '"') {
                if (i + 1 < line.size() && line.at(i + 1) == '"') {
                    cur += '"';
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                cur += c; // 引号内的逗号、空格原样保留
            }
        } else {
            if (c == '"') {
                inQuotes = true; // 字段以引号开头
            } else if (c == ',') {
                fields << cur;
                cur.clear();
            } else {
                cur += c;
            }
        }
    }
    fields << cur; // 最后一个字段
    return fields;
}

bool StringUtils::isBlank(const QString& str)
{
    return str.trimmed().isEmpty();
}
