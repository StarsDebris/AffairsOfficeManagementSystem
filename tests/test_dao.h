#pragma once

#include <QObject>

class TestDao : public QObject {
    Q_OBJECT
private slots:
    void initTestCase();
    void cleanupTestCase();
    void testStudentCrud();
    void testUserCrud();
    void testAuditCount();
    void testCourseInsert();
};
