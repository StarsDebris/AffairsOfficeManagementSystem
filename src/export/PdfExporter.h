#pragma once

#include <QString>

class PdfExporter {
public:
    static bool exportWeek(int weekNum, const QString& filePath);
};