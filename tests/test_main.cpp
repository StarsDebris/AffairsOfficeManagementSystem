#include "test_common.h"
#include "test_connection_pool.h"
#include "test_dao.h"
#include "test_optimistic_lock.h"

#include <QCoreApplication>
#include <QTest>

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    registerMysqlDriver();

    int status = 0;
    {
        TestConnectionPool t1;
        status |= QTest::qExec(&t1, argc, argv);
    }
    {
        TestDao t2;
        status |= QTest::qExec(&t2, argc, argv);
    }
    {
        TestOptimisticLock t3;
        status |= QTest::qExec(&t3, argc, argv);
    }
    return status;
}
