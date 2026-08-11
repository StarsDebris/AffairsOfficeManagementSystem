// =================================================================
// ExportManager.h —— 导出调度器（门面模式 Facade）
// =================================================================
// UI 层只和 ExportManager 打交道，不直接调 PdfExporter/ExcelExporter。
// 加新格式时只需扩展 enum 和 switch，调用方不动。
// =================================================================

#pragma once
#include <QString>

class ExportManager {
public:
    // 导出格式枚举，存到 QComboBox::addItem(data) 里
    enum Format { Pdf, Csv };

    /// 统一导出入口：选周、选格式、选路径，内部调对应 Exporter
    static bool exportWeek(int weekNum, Format fmt, const QString& filePath);
};
