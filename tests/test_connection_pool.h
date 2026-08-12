#pragma once

#include <QObject>

class TestConnectionPool : public QObject {
    Q_OBJECT
private slots:
    void initTestCase();
    void cleanupTestCase();
    void testGetConnection();
    void testConnectionReuse();
    void testConcurrentBorrow();
};
