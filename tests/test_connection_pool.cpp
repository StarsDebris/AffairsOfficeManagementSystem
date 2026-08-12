#include "test_connection_pool.h"
#include "test_common.h"

#include "database/ConnectionGuard.h"
#include "database/ConnectionPool.h"

#include <QSqlQuery>
#include <atomic>
#include <thread>
#include <vector>

void TestConnectionPool::initTestCase()
{
    registerMysqlDriver();
    QVERIFY(ConnectionPool::instance()->initialize());
}

void TestConnectionPool::cleanupTestCase()
{
    ConnectionPool::instance()->closeAll();
}

void TestConnectionPool::testGetConnection()
{
    ConnectionGuard guard;
    QVERIFY(guard.isValid());
    QVERIFY(guard.db().isOpen());

    QSqlQuery q(guard.db());
    QVERIFY(q.exec("SELECT 1"));
    QVERIFY(q.next());
    QCOMPARE(q.value(0).toInt(), 1);
}

void TestConnectionPool::testConnectionReuse()
{
    QString firstName;
    {
        ConnectionGuard guard;
        QVERIFY(guard.isValid());
        firstName = guard.db().connectionName();
    } // 离开作用域 → 自动归还

    ConnectionGuard guard2;
    QVERIFY(guard2.isValid());
    QVERIFY(guard2.db().isOpen());
    QVERIFY(!guard2.db().connectionName().isEmpty());
}

void TestConnectionPool::testConcurrentBorrow()
{
    constexpr int kThreads = 8;
    std::atomic<int> okCount{0};
    std::vector<std::thread> threads;
    for (int i = 0; i < kThreads; ++i) {
        threads.emplace_back([&okCount]() {
            ConnectionGuard guard;
            if (guard.isValid() && guard.db().isOpen()) {
                QSqlQuery q(guard.db());
                if (q.exec("SELECT 1") && q.next() && q.value(0).toInt() == 1)
                    ++okCount;
            }
        });
    }
    for (auto& t : threads)
        t.join();

    QCOMPARE(okCount.load(), kThreads);
}
