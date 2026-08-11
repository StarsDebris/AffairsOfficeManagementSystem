// =================================================================
// ConnectionPool.cpp —— 连接池实现
// =================================================================

#include "ConnectionPool.h"
#include "utils/Constants.h"
#include "utils/DbConfig.h"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>

// =================================================================
// instance() —— 单例入口（函数内 static 变量，C++11 起线程安全）
// =================================================================

ConnectionPool* ConnectionPool::instance()
{
    static ConnectionPool pool;
    return &pool;
}

ConnectionPool::~ConnectionPool()
{
    closeAll();
}

// =================================================================
// initialize() —— 预建 DB_POOL_MIN 个连接
// =================================================================

bool ConnectionPool::initialize()
{
    QString name;
    for (int i = 0; i < Constants::DB_POOL_MIN; ++i) {
        name = createConnection();
        if (name.isEmpty()) {
            // 任一连接建立失败，已建立的保留在 m_pool 中，调用方可重试
            return false;
        }
        m_pool.enqueue(name);
        ++m_activeCount;
    }
    m_initialized = true;
    return true;
}

// =================================================================
// getConnection() —— 从池中取连接
// =================================================================
// 逻辑：池不空 → dequeue 取出（跳过死连接）→ 池空未满 → 新建 → 池满 → 拒绝

QSqlDatabase ConnectionPool::getConnection()
{
    QMutexLocker locker(&m_mutex);

    if (!m_initialized && !initialize())
        return {};

    // 遍历空闲连接，跳过已断开的（MySQL wait_timeout 等原因）
    while (!m_pool.isEmpty()) {
        QString name    = m_pool.dequeue();
        QSqlDatabase db = QSqlDatabase::database(name, false);
        if (db.isOpen())
            return db;
        // 死连接 → 清理，试下一个（while 循环而非递归，避免死锁）
        QSqlDatabase::removeDatabase(name);
        --m_activeCount;
    }

    // 池空时按需扩建（不超过上限）
    if (m_activeCount < Constants::DB_POOL_MAX) {
        QString name = createConnection();
        if (name.isEmpty())
            return {};
        ++m_activeCount;
        return QSqlDatabase::database(name, false);
    }

    // 已达上限，拒绝分配
    return {};
}

// =================================================================
// releaseConnection() / isConnected() / closeAll()
// =================================================================

void ConnectionPool::releaseConnection(const QSqlDatabase& db)
{
    QMutexLocker locker(&m_mutex);
    if (db.isValid())
        m_pool.enqueue(db.connectionName());
}

bool ConnectionPool::isConnected()
{
    QMutexLocker locker(&m_mutex);
    if (!m_initialized || m_pool.isEmpty())
        return false;
    return QSqlDatabase::database(m_pool.head(), false).isOpen();
}

void ConnectionPool::closeAll()
{
    QMutexLocker locker(&m_mutex);
    // 遍历 Qt 全局注册表——除了池中空闲连接，被借出未还的也会被关闭
    QStringList names = QSqlDatabase::connectionNames();
    for (const auto& name : names)
        QSqlDatabase::removeDatabase(name);
    m_pool.clear();
    m_activeCount = 0;
    m_initialized = false;
}

int ConnectionPool::activeConnections() const
{
    return m_activeCount;
}

// =================================================================
// createConnection() —— 建立一条 MySQL 连接
// =================================================================

QString ConnectionPool::createConnection()
{
    static int counter = 0;
    QString name       = QString("conn_%1").arg(counter++);

    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL", name);
    db.setHostName(DbConfig::host());
    db.setPort(DbConfig::port());
    db.setDatabaseName(DbConfig::database());
    db.setUserName(DbConfig::user());
    db.setPassword(DbConfig::password());
    db.setConnectOptions("MYSQL_OPT_CONNECT_TIMEOUT=3;MYSQL_OPT_READ_TIMEOUT=5");

    if (!db.open()) {
        qWarning() << "数据库连接失败:" << db.lastError().text();
        QSqlDatabase::removeDatabase(name);
        return {};
    }

    // 强制 UTF-8 编码，避免中文乱码
    QSqlQuery query(db);
    query.exec("SET NAMES 'utf8mb4'");
    return name;
}
