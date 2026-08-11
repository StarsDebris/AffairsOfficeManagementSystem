#include "StudentEditDialog.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

StudentEditDialog::StudentEditDialog(QWidget* parent, Student stu)
{
    auto* layout     = new QVBoxLayout(this);
    auto* form       = new QFormLayout();
    auto* btn_layout = new QHBoxLayout();

    form->addRow("学号：", m_studentNo_edit = new QLineEdit(this));
    form->addRow("姓名：", m_name_edit = new QLineEdit(this));
    form->addRow("班级：", m_classname_edit = new QLineEdit(this));
    form->addRow("电话：", m_phone_edit = new QLineEdit(this));

    m_student = stu;

    if (!m_student.studentNo.isEmpty())
        m_studentNo_edit->setText(m_student.studentNo);
    if (!m_student.name.isEmpty())
        m_name_edit->setText(m_student.name);
    if (!m_student.className.isEmpty())
        m_classname_edit->setText(m_student.className);
    if (!m_student.phone.isEmpty())
        m_phone_edit->setText(m_student.phone);

    m_confirm_btn = new QPushButton("确认");
    m_cancel_btn  = new QPushButton("取消");

    btn_layout->addWidget(m_confirm_btn);
    btn_layout->addWidget(m_cancel_btn);

    layout->addLayout(form);
    layout->addLayout(btn_layout);

    connect(m_confirm_btn, &QPushButton::clicked, this, &StudentEditDialog::onAccept);
    connect(m_cancel_btn, &QPushButton::clicked, this, &QDialog::reject);
}

Student StudentEditDialog::editedStudent() const
{
    return m_student;
}

void StudentEditDialog::onAccept()
{
    m_student.studentNo = m_studentNo_edit->text();
    m_student.name      = m_name_edit->text();
    m_student.className = m_classname_edit->text();
    m_student.phone     = m_phone_edit->text();
    accept();
}
