// =================================================================
// PdfExporter.cpp —— 周排班表 PDF 导出
// =================================================================
// 技术栈：QPrinter（虚拟打印机）+ QPainter（画布 API）
// QPrinter 把"打印内容"输出为 PDF 文件，QPainter 负责在上面画线写字
// 和屏幕上画 QWidget 同理——都有坐标系、画笔、字体
// =================================================================

#include "PdfExporter.h"
#include "database/AssignmentDAO.h"
#include "database/DutySlotDAO.h"
#include "utils/Constants.h"

#include <QPageLayout> // 页面方向：横版/竖版
#include <QPageSize>   // 纸张尺寸：A4/A3 等
#include <QPainter>
#include <QPen>
#include <QPrinter>
#include <QRect>
#include <qnamespace.h>

bool PdfExporter::exportWeek(int weekNum, const QString& filePath)
{
    // ── QPrinter：虚拟打印机，输出 PDF 文件 ─────────────────────
    // HighResolution：300 DPI 打印精度，屏幕上看起来和打印效果一致
    QPrinter printer(QPrinter::HighResolution);
    // 输出格式——PdfFormat 是 PDF，也可选 NativeFormat 调真实打印机
    printer.setOutputFormat(QPrinter::PdfFormat);
    // 输出到指定路径，不弹出系统打印对话框
    printer.setOutputFileName(filePath);
    // A4 纸张（210mm × 297mm），QPageSize 管理标准纸型
    printer.setPageSize(QPageSize(QPageSize::A4));
    // Landscape = 横版（宽 > 高），Portrait = 竖版（高 > 宽）
    printer.setPageOrientation(QPageLayout::Landscape);

    // ── 查库：第 weekNum 周的时段和分配 ─────────────────────────
    DutySlotDAO dslotDao;
    AssignmentDAO assignDao;
    auto dslots  = dslotDao.getByWeek(weekNum);
    auto assigns = assignDao.getByWeek(weekNum);

    QMap<int, QString> assignMap;
    for (const auto& a : assigns)
        assignMap.insert(a.dutySlotId, a.studentName);

    // ── QPainter：绘图引擎 ──────────────────────────────────────
    // begin(&printer) 把画布绑定到 PDF 页面，之后所有 drawXxx() 都画在 PDF 上
    // 如果打印机不可用（驱动缺失等），begin 返回 false
    QPainter painter;
    if (!painter.begin(&printer))
        return false;

    QRectF page = printer.pageRect(QPrinter::DevicePixel); // 以设备像素为单位的可画区域
    int left    = 50;                                      // 左边距，给节次标题留空间
    int top     = 200;                                     // 上边距，给大标题留空间
    int right   = static_cast<int>(page.width()) - 30;     // 右边距
    int bottom  = static_cast<int>(page.height()) - 50;    // 下边距
    int tableW  = right - left;                            // 表格总宽
    int tableH  = bottom - top;                            // 表格总高
    int colW    = tableW / 8;                              // 8列：1列节次 + 7列星期
    int rowH    = tableH / 13;                             // 13行：1行表头 + 12行节次

    // 画表格外框——浅灰填充

    // 因为边宽，所有使用精细计算 painter.fillRect(left, top, tableW, tableH, Qt::lightGray);
    painter.fillRect(left, top, colW * 8, 13 * rowH, Qt::lightGray);

    // ---- 画表头（星期）和纵轴标签（节次）----
    painter.setPen(QPen(Qt::black, 1));
    QFont headerFont("Microsoft YaHei", 10, QFont::Bold);
    QFont cellFont("Microsoft YaHei", 9);

    // 表头背景填充浅蓝色
    painter.setFont(headerFont);
    painter.fillRect(left, top, colW * 8, rowH, QColor("#1976D2"));
    painter.setPen(QPen(Qt::white, 1));

    // 第一列 = "星期/节次"，第2-8列 = 周一到周日
    for (int c = 0; c < 8; ++c) {
        int cx = left + c * colW;
        painter.drawRect(cx, top, colW, rowH); // 表头格子边框
        if (c == 0)
            painter.drawText(cx, top, colW, rowH, Qt::AlignCenter, "星期/节次");
        else
            painter.drawText(
                cx, top, colW, rowH, Qt::AlignCenter,
                Constants::WEEKDAY_NAMES[c]
            ); // c=1→"周一"
    }

    // ---- 纵轴标签（6 个时段，每段 2 节次）----
    // 重新算 rowH：6 数据行 + 1 表头 = 7 行
    int dataRows = 6;
    int totalRows = dataRows + 1;  // 7 行
    rowH = tableH / totalRows;
    const char* periodLabels[] = {"上午1-2节","上午3-4节","下午5-6节","下午7-8节","晚上9-10节","晚上11-12节"};

    painter.setFont(cellFont);
    painter.fillRect(left, top + rowH, colW, dataRows * rowH, QColor("#1976D2"));
    painter.setPen(QPen(Qt::white, 1));
    for (int r = 0; r < dataRows; ++r) {
        int cy = top + rowH + r * rowH;
        painter.drawRect(left, cy, colW, rowH);
        painter.drawText(left, cy, colW, rowH, Qt::AlignCenter, periodLabels[r]);
    }

    // ---- 数据格：6 行 × 7 列 ----
    painter.setPen(QPen(Qt::black, 1));
    painter.setFont(cellFont);
    for (int r = 0; r < dataRows; ++r) {
        int startP = r * 2 + 1;  // 行 0→第1节, 行 1→第3节, ...
        for (int c = 0; c < 7; ++c) {
            int cx = left + colW + c * colW;
            int cy = top + rowH + r * rowH;

            for (const auto& slot : dslots) {
                if (slot.startPeriod == startP && slot.dayOfWeek == c + 1) {
                    if (assignMap.contains(slot.id)) {
                        painter.fillRect(
                            cx + 1, cy + 1, colW - 2, rowH - 2, QColor(Constants::COLOR_CELL_ASSIGNED));
                        painter.drawText(cx, cy, colW, rowH, Qt::AlignCenter, assignMap[slot.id]);
                    }
                    break;
                }
            }

            painter.drawRect(cx, cy, colW, rowH);
        }
    }

    // 表头重画（因为 rowH 变了）
    painter.setFont(headerFont);
    painter.fillRect(left, top, colW * 8, rowH, QColor("#1976D2"));
    painter.setPen(QPen(Qt::white, 1));
    for (int c = 0; c < 8; ++c) {
        int cx = left + c * colW;
        painter.drawRect(cx, top, colW, rowH);
        if (c == 0)
            painter.drawText(cx, top, colW, rowH, Qt::AlignCenter, "星期/节次");
        else
            painter.drawText(cx, top, colW, rowH, Qt::AlignCenter, Constants::WEEKDAY_NAMES[c]);
    }

    painter.setPen(QPen(Qt::black));
    painter.setFont(QFont("Microsoft YaHei", 12));
    painter.drawText(100, 100, QString("第%1周 排班表").arg(weekNum));

    // end()：释放画布资源，把内容写入 PDF 文件（不调 end 文件不完整）
    painter.end();
    return true;
}
