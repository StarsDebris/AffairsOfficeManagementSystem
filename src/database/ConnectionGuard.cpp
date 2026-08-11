// =================================================================
// ConnectionGuard.cpp —— RAII 连接守卫实现
// =================================================================

#include "ConnectionGuard.h"
#include "ConnectionPool.h"

ConnectionGuard::ConnectionGuard()
{
    m_db = ConnectionPool::instance()->getConnection();
}

ConnectionGuard::~ConnectionGuard()
{
    // 仅归还有效连接——无效连接说明当初取的时候就失败了，无需归还
    if (m_db.isValid())
        ConnectionPool::instance()->releaseConnection(m_db);
}

QSqlDatabase& ConnectionGuard::db()
{
    return m_db;
}

bool ConnectionGuard::isValid() const
{
    return m_db.isValid();
}
