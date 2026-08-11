#pragma once

#include <QString>
class ExcelExporter {
public:
    static bool exportWeek(int weekNum, const QString& filePath);
};