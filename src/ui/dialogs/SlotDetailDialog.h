#pragma once

#include <QDialog>
#include <QListWidget>

class SlotDetailDialog : public QDialog {
    Q_OBJECT
public:
    SlotDetailDialog(int slotId, int weekNum, QWidget* parent = nullptr);
    int selectedStudentId() const;

private slots:
    void onAccept();

private:
    int m_slotId;
    int m_weekNum;
    int m_selectedStudentId = 0;
    QListWidget* m_studentList;
};