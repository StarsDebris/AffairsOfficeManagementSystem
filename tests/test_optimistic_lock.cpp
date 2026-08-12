#include "test_optimistic_lock.h"
#include "test_common.h"

#include "database/AssignmentDAO.h"
#include "database/DutySlotDAO.h"
#include "database/StudentDAO.h"
#include "models/DutySlot.h"
#include "models/Student.h"

#include <QSqlQuery>
#include <atomic>
#include <thread>

static int m_slotId   = 0;
static int m_stuA     = 0;
static int m_stuB     = 0;
static int m_assignId = 0;

void TestOptimisticLock::initTestCase()
{
    registerMysqlDriver();

    // 两个测试学生
    StudentDAO stuDao;
    Student a;
    a.studentNo = "TEST_A";
    a.name      = "测试甲";
    a.className = "测试班";
    Student b;
    b.studentNo = "TEST_B";
    b.name      = "测试乙";
    b.className = "测试班";
    m_stuA = stuDao.insert(a);
    m_stuB = stuDao.insert(b);
    QVERIFY(m_stuA > 0 && m_stuB > 0);

    // 测试时段：(17, 7, 1-1) 与预置 714 条（每段 2 节）不冲突
    DutySlot slot;
    slot.weekNum     = 17;
    slot.dayOfWeek   = 7;
    slot.startPeriod = 1;
    slot.endPeriod   = 1;
    m_slotId = DutySlotDAO().insert(slot);
    QVERIFY(m_slotId > 0);

    // 一条分配，version = 1
    ConnectionGuard guard;
    QVERIFY(guard.isValid());
    QSqlQuery q(guard.db());
    q.prepare("INSERT INTO duty_assignments (duty_slot_id, student_id, assigned_by, version) "
              "VALUES (?, ?, ?, 1)");
    q.addBindValue(m_slotId);
    q.addBindValue(m_stuA);
    q.addBindValue(1);
    QVERIFY(q.exec());
    m_assignId = q.lastInsertId().toInt();
    QVERIFY(m_assignId > 0);
}

void TestOptimisticLock::cleanupTestCase()
{
    execSql(QString("DELETE FROM duty_assignments WHERE duty_slot_id = %1").arg(m_slotId));
    execSql(QString("DELETE FROM duty_slots WHERE id = %1").arg(m_slotId));
    execSql(QString("DELETE FROM students WHERE id = %1 OR id = %2").arg(m_stuA).arg(m_stuB));
}

void TestOptimisticLock::testReassignVersionConflict()
{
    std::atomic<int> success{0};
    std::atomic<int> failed{0};

    // 两个"用户"同时拿 version=1 去重新分配
    std::thread t1([&]() {
        if (AssignmentDAO().reassign(m_assignId, m_stuB, 1))
            ++success;
        else
            ++failed;
    });
    std::thread t2([&]() {
        if (AssignmentDAO().reassign(m_assignId, m_stuA, 1))
            ++success;
        else
            ++failed;
    });
    t1.join();
    t2.join();

    // 版本冲突：恰好一个成功、一个失败（失败者需刷新后重试）
    QCOMPARE(success.load(), 1);
    QCOMPARE(failed.load(), 1);
}
