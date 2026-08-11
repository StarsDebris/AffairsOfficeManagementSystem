#pragma once

#include <QFrame>
#include <QTextBrowser>

class DetailPanel : public QFrame {
    Q_OBJECT
public:
    explicit DetailPanel(QWidget* parent = nullptr);
    bool showSlotInfo(int slotId);
    bool showStudentInfo(int studentId);

private:
    QTextBrowser* m_browser;
};