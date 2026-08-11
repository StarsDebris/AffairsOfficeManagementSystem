#include "StudentPanel.h"
#include "database/CourseDAO.h"
#include "database/DutySlotDAO.h"
#include "database/StudentDAO.h"
#include "models/DutySlot.h"
#include "models/Student.h"

#include <QBoxLayout>
#include <QList>

StudentPanel::StudentPanel(QWidget* parent) : QFrame(parent)
{
    setObjectName("studentPanel");

    auto* layout = new QVBoxLayout(this);
    m_list       = new QListWidget(this);
    m_StuEid_btn = new QPushButton("添加学生");

    layout->addWidget(m_StuEid_btn);
    layout->addWidget(m_list);

    connect(m_StuEid_btn, &QPushButton::clicked, this, &StudentPanel::addStudentRequested);

    connect(m_list, &QListWidget::currentRowChanged, this, [this](int row) {
        if (row < 0)
            return;
        int studentId = m_list->item(row)->data(Qt::UserRole).toInt();
        emit studentSelected(studentId);
    });
}

bool StudentPanel::showFreeStudents(int slotId, int weekNum)
{
    m_list->clear();

    DutySlotDAO dslotDao;
    CourseDAO courseDao;
    StudentDAO studentDao;

    DutySlot dslot = dslotDao.getById(slotId);
    QList<int> freeIds =
        courseDao.findFreeStudents(dslot.dayOfWeek, dslot.startPeriod, dslot.endPeriod, weekNum);

    for (const auto& id : freeIds) {
        Student stu = studentDao.getById(id);
        if (!stu.isValid())
            continue;
        auto* item = new QListWidgetItem(QString("%1 - %2").arg(stu.name, stu.className));
        item->setData(Qt::UserRole, stu.id);
        m_list->addItem(item);
    }

    return true;
}
