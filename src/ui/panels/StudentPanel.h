#pragma once
#include <QFrame>
#include <QListWidget>
#include <QPushButton>

class StudentPanel : public QFrame {
    Q_OBJECT
public:
    explicit StudentPanel(QWidget* parent = nullptr);

    bool showFreeStudents(int slotId, int weekNum);

signals:
    void studentSelected(int studentId);
    void addStudentRequested();

private:
    QListWidget* m_list;
    QPushButton* m_StuEid_btn;
};