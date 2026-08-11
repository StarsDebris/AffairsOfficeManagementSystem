// =================================================================
// CsvValidator.h —— CSV 数据验证器
// =================================================================
// 设计要点：
// - 每个 CsvImporter::import() 调用时创建一个实例，验证全部行后销毁
// - 三个 validate 方法将所有错误收集到 m_errors，调用方最后通过 errors() 统一获取
// - 数据驱动验证用 struct 数组，加新规则只需加数据行，不修改循环逻辑
// =================================================================

#pragma once
#include <QStringList>

class CsvValidator {
public:
    /// 检查必填列非空：姓名/学号/班级/星期/起止节次/起止周（共 8 列）
    bool validateRequired(QStringList row, int rowNum);

    /// 检查数值列：能否转整数 → 是否在范围内 → 开始≤结束
    bool validateNumeric(QStringList row, int rowNum);

    /// 检查学号唯一性（跳过表头行），重复时报告两行的行号
    bool validateUnique(QList<QStringList> allRows);

    /// 返回收集到的全部错误信息，无错误时返回空列表
    QList<QString> errors();

private:
    QList<QString> m_errors;
};
