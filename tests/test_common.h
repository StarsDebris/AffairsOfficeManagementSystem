#pragma once

#include "database/ConnectionGuard.h"
#include "database/qsql_mysql_p.h"

#include <QSqlDatabase>
#include <QSqlDriver>
#include <QSqlDriverCreator>
#include <QSqlQuery>
#include <QtTest>

/// 注册内嵌的 QMYSQL 驱动（与 main.cpp 一致），幂等
inline void registerMysqlDriver()
{
    static bool done = false;
    if (!done) {
        QSqlDatabase::registerSqlDriver("QMYSQL", new QSqlDriverCreator<QMYSQLDriver>);
        done = true;
    }
}

/// 执行一条无需参数的 SQL（用于清理测试数据），忽略结果
inline void execSql(const QString& sql)
{
    ConnectionGuard guard;
    if (guard.isValid()) {
        QSqlQuery q(guard.db());
        q.exec(sql);
    }
}
