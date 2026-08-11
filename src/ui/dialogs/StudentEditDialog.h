#pragma once

#include "models/Student.h"

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>

class StudentEditDialog : public QDialog {
    Q_OBJECT
public:
    explicit StudentEditDialog(QWidget* parent = nullptr, Student stu = {});

    Student editedStudent() const;

private slots:
    void onAccept();

private:
    QLineEdit* m_studentNo_edit;
    QLineEdit* m_name_edit;
    QLineEdit* m_classname_edit;
    QLineEdit* m_phone_edit;
    QPushButton* m_confirm_btn;
    QPushButton* m_cancel_btn;
    Student m_student;
};