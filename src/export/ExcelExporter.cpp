// =================================================================
// ExcelExporter.cpp —— CSV 排班表导出（Excel/WPS 可直接打开）
// =================================================================

#include "ExcelExporter.h"
#include "database/AssignmentDAO.h"
#include "database/DutySlotDAO.h"
#include "utils/Constants.h"

#include <QFile>
#include <QTextStream>

bool ExcelExporter::exportWeek(int weekNum, const QString& filePath)
{
    // 1. 查库——和 PdfExporter 完全一样
    DutySlotDAO dslotDao;
    AssignmentDAO assignDao;
    auto dslots  = dslotDao.getByWeek(weekNum);
    auto assigns = assignDao.getByWeek(weekNum);

    // slotId → 学生名，O(1) 查找
    QMap<int, QString> assignMap;
    for (const auto& a : assigns)
        assignMap.insert(a.dutySlotId, a.studentName);

    // 2. 构建 12×7 的二维查找表，key = "period-day"
    // 按节次→星期查找，比每次遍历 dslots 快
    QMap<int, QMap<int, QString>> table;
    for (const auto& slot : dslots) {
        table[slot.startPeriod][slot.dayOfWeek] =
            assignMap.value(slot.id);  // 有分配=学生名，没分配=空串
    }

    // 3. 写文件——UTF-8 BOM，Excel/WPS 双击能正确打开中文
    QFile file(filePath);
    if (!file.open(QFile::WriteOnly | QFile::Text))
        return false;

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << "\xEF\xBB\xBF";  // UTF-8 BOM，告诉 Excel 这是 UTF-8 编码

    // 标题行
    out << "第" << weekNum << "周 排班表\n\n";

    // 表头：第1列=星期/节次，之后 7 列=周一到周日
    out << "星期/节次";
    for (int d = 1; d <= 7; ++d)
        out << "," << Constants::WEEKDAY_NAMES[d];
    out << "\n";

    // 6 个时段（每段2节次），每行 8 列（时段标签 + 7 天）
    const char* periodLabels[] = {"上午1-2节","上午3-4节","下午5-6节","下午7-8节","晚上9-10节","晚上11-12节"};
    for (int r = 0; r < 6; ++r) {
        int p = r * 2 + 1;  // 行 0→第1节, 行 1→第3节, ...
        out << periodLabels[r];
        for (int d = 1; d <= 7; ++d)
            out << "," << table[p][d];
        out << "\n";
    }

    file.close();
    return true;
}
