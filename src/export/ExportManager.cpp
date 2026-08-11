#include "ExportManager.h"
#include "PdfExporter.h"
#include "ExcelExporter.h"

// 简单的分发器——根据 Format 枚举选择调用哪个 Exporter
// 两个 Exporter 都是 static 方法，ExportManager 也不需要实例化
bool ExportManager::exportWeek(int weekNum, Format fmt, const QString& filePath)
{
    switch (fmt) {
    case Pdf:
        return PdfExporter::exportWeek(weekNum, filePath);
    case Csv:
        return ExcelExporter::exportWeek(weekNum, filePath);
    }
    return false;
}
