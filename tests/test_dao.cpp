#include "test_dao.h"
#include "test_common.h"

#include "database/AuditDAO.h"
#include "database/CourseDAO.h"
#include "database/StudentDAO.h"
#include "database/UserDAO.h"
#include "models/Course.h"
#include "models/Student.h"
#include "utils/PasswordUtils.h"

void TestDao::initTestCase()
{
    registerMysqlDriver();
}

void TestDao::cleanupTestCase()
{
    // 清理本测试产生的数据（前缀均为 TEST / test_）
    execSql("DELETE FROM audit_log WHERE table_name = 'test_table'");
    execSql("DELETE FROM students WHERE student_no LIKE 'TEST%'");
    execSql("DELETE FROM users WHERE username LIKE 'test_%'");
}

void TestDao::testStudentCrud()
{
    StudentDAO dao;

    Student s;
    s.studentNo = "TEST001";
    s.name      = "测试学生";
    s.className = "测试班";

    const int id = dao.insert(s);
    QVERIFY(id > 0);

    Student got = dao.getByStudentNo("TEST001");
    QVERIFY(got.isValid());
    QCOMPARE(got.id, id);
    QCOMPARE(got.name, s.name);

    // 更新
    got.className = "测试班2";
    QVERIFY(dao.update(got));
    QCOMPARE(dao.getByStudentNo("TEST001").className, QString("测试班2"));

    // 软删除：is_active=0，查询不再返回
    QVERIFY(dao.remove(id));
    QVERIFY(!dao.getByStudentNo("TEST001").isValid());
}

void TestDao::testUserCrud()
{
    UserDAO dao;
    const QString name = "test_user";

    const int id = dao.insert(name, PasswordUtils::hash("123456"), "editor");
    QVERIFY(id > 0);

    QVERIFY(dao.verifyPassword(id, PasswordUtils::hash("123456")));
    QVERIFY(!dao.verifyPassword(id, PasswordUtils::hash("wrong")));

    QVERIFY(dao.updatePassword(id, PasswordUtils::hash("newpass")));
    QVERIFY(dao.verifyPassword(id, PasswordUtils::hash("newpass")));

    // 用户名唯一约束：重复插入失败
    QCOMPARE(dao.insert(name, "x", "editor"), -1);
}

void TestDao::testAuditCount()
{
    const int before = AuditDAO::count();
    QVERIFY(before >= 0);

    QVERIFY(AuditDAO::log(1, "TEST", "test_table", 0, "", ""));
    QCOMPARE(AuditDAO::count(), before + 1);
}

void TestDao::testCourseInsert()
{
    // 准备一个测试学生
    StudentDAO stuDao;
    Student s;
    s.studentNo = "TEST002";
    s.name      = "测试学生乙";
    s.className = "测试班";
    const int stuId = stuDao.insert(s);
    QVERIFY(stuId > 0);

    Course c;
    c.studentId   = stuId;
    c.courseName  = "测试课程";
    c.dayOfWeek   = 1;
    c.startPeriod = 1;
    c.endPeriod   = 2;
    c.weekStart   = 1;
    c.weekEnd     = 17;
    c.weekPattern = "1-17";

    const int cid = CourseDAO().insert(c);
    QVERIFY(cid > 0);

    const auto list = CourseDAO().getByStudent(stuId);
    QVERIFY(!list.isEmpty());
    QCOMPARE(list.first().courseName, QString("测试课程"));
}
