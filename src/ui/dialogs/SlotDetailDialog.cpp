#include "SlotDetailDialog.h"
#include "database/CourseDAO.h"
#include "database/DutySlotDAO.h"
#include "database/StudentDAO.h"
#include "models/DutySlot.h"
#include "models/Student.h"
#include "utils/Constants.h"

#include <QBoxLayout>
#include <QLabel>
#include <QPushButton>

SlotDetailDialog::SlotDetailDialog(int slotId, int weekNum, QWidget* parent)
    : QDialog(parent), m_slotId(slotId), m_weekNum(weekNum)
{

    auto* layout     = new QVBoxLayout(this);
    auto* stu_layout = new QVBoxLayout();
    auto* btn_layout = new QHBoxLayout();

    DutySlotDAO dslotDao;
    CourseDAO courseDao;
    StudentDAO stuDao;

    DutySlot dslot = dslotDao.getById(slotId);

    QList<int> stuIds =
        courseDao.findFreeStudents(dslot.dayOfWeek, dslot.startPeriod, dslot.endPeriod, weekNum);

    m_studentList = new QListWidget(this);
    auto* confirm = new QPushButton("确定");
    auto* cancel  = new QPushButton("取消");
    auto* label   = new QLabel(QString("第%1周 %2 %3")
                                   .arg(dslot.weekNum)
                                   .arg(Constants::WEEKDAY_NAMES[dslot.dayOfWeek])
                                   .arg(Constants::PERIOD_GROUPS[dslot.startPeriod]));

    for (const auto& id : stuIds) {
        Student stu = stuDao.getById(id);
        if (!stu.isValid())
            continue;
        auto* item = new QListWidgetItem(QString("%1 - %2").arg(stu.name, stu.className));
        item->setData(Qt::UserRole, stu.id);
        m_studentList->addItem(item);
    }

    stu_layout->addWidget(label);
    stu_layout->addWidget(m_studentList);
    btn_layout->addWidget(confirm);
    btn_layout->addWidget(cancel);

    layout->addLayout(stu_layout);
    layout->addLayout(btn_layout);

    connect(confirm, &QPushButton::clicked, this, &SlotDetailDialog::onAccept);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
}

int SlotDetailDialog::selectedStudentId() const
{
    return m_selectedStudentId;
}

void SlotDetailDialog::onAccept()
{

    auto* item = m_studentList->currentItem(); // 读取选中行，不是 new
    if (item)
        m_selectedStudentId = item->data(Qt::UserRole).toInt();
    accept();
}
