// =================================================================
// CsvValidator.cpp —— CSV 验证器实现
// =================================================================

#include "CsvValidator.h"

#include <QMap>

// =================================================================
// 必填列定义（列号 + 字段名）
// =================================================================
static const struct {
    int col;
    const char* name;
} requiredFields[] = {
    { 0, "姓名" },     { 1, "学号" },     { 2, "班级" },    { 3, "星期" },
    { 4, "开始节次" }, { 5, "结束节次" }, { 10, "起始周" }, { 11, "结束周" },
};

bool CsvValidator::validateRequired(QStringList row, int rowNum)
{
    bool isError = false;

    if (row.size() < 12) {
        m_errors.append(QString("第%1行: 列数不足（需要13列，实际%2列）")
                        .arg(rowNum).arg(row.size()));
        return false;
    }

    // 遍历全部必填列，收集所有空字段（不在第一个错误处 return）
    for (const auto& field : requiredFields) {
        if (row[field.col].isEmpty()) {
            m_errors.append(QString("第%1行：%2不能为空").arg(rowNum).arg(field.name));
            isError = true;
        }
    }

    return !isError;
}

// =================================================================
// 数值列定义（列号 + 最小值 + 最大值 + 字段名）
// =================================================================
static const struct {
    int col;
    int min;
    int max;
    const char* name;
} numericFields[] = {
    { 3, 1, 7, "星期" },     { 4, 1, 12, "开始节次" }, { 5, 1, 12, "结束节次" },
    { 10, 1, 17, "起始周" }, { 11, 1, 17, "结束周" },
};

bool CsvValidator::validateNumeric(QStringList row, int rowNum)
{
    bool isError = false;

    if (row.size() < 12) {
        m_errors.append(QString("第%1行: 列数不足（需要13列，实际%2列）")
                        .arg(rowNum).arg(row.size()));
        return false;
    }

    // 逐列检查："abc" → 转整数失败 / 值超范围
    bool isNumber = false;
    int value     = 0;
    for (const auto& field : numericFields) {
        value = row[field.col].toInt(&isNumber);
        if (!isNumber) {
            m_errors.append(QString("第%1行：%2内容非数字").arg(rowNum).arg(field.name));
            isError = true;
        } else if (value < field.min || value > field.max) {
            m_errors.append(QString("第%1行：%2内容超出合法范围").arg(rowNum).arg(field.name));
            isError = true;
        }
    }

    // 跨列关系检查："开始节次(5) > 结束节次(3)" 这类逻辑错误
    int startPeriod = row[4].toInt();
    int endPeriod   = row[5].toInt();
    if (startPeriod > endPeriod) {
        m_errors.append(QString("第%1行: 开始节次(%2)不能大于结束节次(%3)")
                        .arg(rowNum).arg(startPeriod).arg(endPeriod));
        isError = true;
    }

    int startWeek = row[10].toInt();
    int endWeek   = row[11].toInt();
    if (startWeek > endWeek) {
        m_errors.append(QString("第%1行: 起始周(%2)不能大于结束周(%3)")
                        .arg(rowNum).arg(startWeek).arg(endWeek));
        isError = true;
    }

    return !isError;
}

bool CsvValidator::validateUnique(QList<QStringList> allRows)
{
    // 整行连接 → 首次出现行号，完全相同的行视为重复
    QMap<QString, int> seen;
    bool isError = false;

    for (int rowNum = 1; rowNum < allRows.size(); ++rowNum) {
        // 用单元分隔符做 key，避免字段本身含逗号时误判重复
        QString key = allRows[rowNum].join(QChar(0x1F));
        if (seen.contains(key)) {
            m_errors.append(QString("完全重复行：第%1行和第%2行")
                            .arg(seen[key]).arg(rowNum));
            isError = true;
        } else {
            seen.insert(key, rowNum);
        }
    }

    return !isError;
}

QList<QString> CsvValidator::errors()
{
    return m_errors;
}
