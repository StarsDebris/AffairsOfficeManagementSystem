#pragma once

#include <QObject>

class TestOptimisticLock : public QObject {
    Q_OBJECT
private slots:
    void initTestCase();
    void cleanupTestCase();
    void testReassignVersionConflict();
};
