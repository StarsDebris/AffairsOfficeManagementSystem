#include "DetailPanel.h"
#include "database/AssignmentDAO.h"
#include "database/DutySlotDAO.h"
#include "database/StudentDAO.h"
#include "models/Assignment.h"
#include "models/Student.h"
#include "utils/Constants.h"

#include <QBoxLayout>

DetailPanel::DetailPanel(QWidget* parent) : QFrame(parent)
{
    setObjectName("detailPanel");

    auto* layout = new QHBoxLayout(this);
    m_browser    = new QTextBrowser(this);

    layout->addWidget(m_browser);
}

bool DetailPanel::showSlotInfo(int slotId)
{
    DutySlotDAO dslotDao;
    AssignmentDAO assignDao;

    DutySlot slot = dslotDao.getById(slotId);
    if (!slot.isValid())
        return false;
    QList<Assignment> assigns = assignDao.getBySlot(slotId);

    QString statusColor = slot.isLocked ? "#E53935" : "#43A047";
    QString statusText  = slot.isLocked ? "已锁定" : "可编辑";

    // 左右分区 + 上下居中：用 table 全高 + valign=middle
    QString html = QString(
        "<table width='100%%' height='100%%' style='border-collapse:collapse;'>"
        "<tr><td height='50%%'></td></tr>"  // 顶部空白
        "<tr><td><table width='100%%' style='border-collapse:collapse;'>"
        "<tr valign='middle'>"

        // 左区——时段信息
        "<td width='33%%' style='text-align:center; padding:12px; "
        "    border-right:1px solid #BDBDBD;'>"
        "  <div style='font-size:16px; font-weight:bold; color:#212121;'>"
        "    第%1周 %2</div>"
        "  <div style='font-size:13px; color:#757575; margin-top:4px;'>%3</div>"
        "  <span style='display:inline-block; background:%4; color:white; "
        "               border-radius:3px; padding:2px 8px; margin-top:6px; "
        "               font-size:11px;'>%5</span>"
        "</td>"

        // 右区——值班安排
        "<td width='67%%' style='padding:12px 20px;'>"
    ).arg(slot.weekNum)
     .arg(Constants::WEEKDAY_NAMES[slot.dayOfWeek])
     .arg(Constants::PERIOD_GROUPS[slot.startPeriod])
     .arg(statusColor, statusText);

    if (!assigns.isEmpty()) {
        html += "<div style='font-size:13px; font-weight:bold; color:#424242; "
                "margin-bottom:6px;'>当前值班</div>";
        for (const auto& a : assigns) {
            html += QString(
                "<div style='margin-bottom:4px;'>"
                "  <span style='font-size:14px; font-weight:bold; color:#212121;'>%1</span>"
                "  <span style='font-size:11px; color:#757575; margin-left:6px;'>%2 | %3</span>"
                "</div>"
            ).arg(a.studentName, a.studentNo, a.className);
        }
    } else {
        html += "<div style='font-size:13px; color:#9E9E9E;'>暂无值班安排</div>";
    }
    html += "</td></tr></table></td></tr><tr><td height='50%%'></td></tr></table>";
    m_browser->setHtml(html);

    return true;
}

bool DetailPanel::showStudentInfo(int studentId)
{
    StudentDAO stuDao;

    Student stu = stuDao.getById(studentId);
    if (!stu.isValid())
        return false;

    // 左右分区：左=基本信息（居中），右=占位，中间竖线分割
    QString html = QString(
        "<table width='100%%' height='100%%' style='border-collapse:collapse;'>"
        "<tr><td height='50%%'></td></tr>"
        "<tr><td><table width='100%%' style='border-collapse:collapse;'>"
        "<tr valign='middle'>"

        // 左区——基本信息
        "<td width='50%%' style='text-align:center; padding:8px; "
        "    border-right:1px solid #BDBDBD;'>"
        "  <div style='font-size:16px; font-weight:bold; color:#212121;'>%1</div>"
        "  <div style='font-size:12px; color:#757575; margin-top:6px;'>学号 %2</div>"
        "  <div style='font-size:12px; color:#757575;'>班级 %3</div>"
        "</td>"

        // 右区
        "<td width='50%%' style='text-align:center; padding:8px;'>"
        "  <div style='font-size:12px; color:#757575;'>电话 %4</div>"
        "</td>"

        "</tr></table></td></tr><tr><td height='50%%'></td></tr></table>"
    ).arg(stu.name, stu.studentNo, stu.className, stu.phone.isEmpty() ? "未填写" : stu.phone);

    m_browser->setHtml(html);
    return true;
}
