// =================================================================
// ConnectionPool.h —— MySQL 连接池（单例，线程安全）
// =================================================================
// 设计要点：
// - 池中存的是连接名（QString）而非 QSqlDatabase 对象——避免隐式共享引用计数踩踏
// - 所有公共方法用 QMutexLocker 包裹——保证线程安全
// - 连接用完必须 releaseConnection() 归还，否则池子会枯竭
// =================================================================

#pragma once
#include <QSqlDatabase>
#include <QQueue>
#include <QMutex>

class ConnectionPool {
public:
    /// 获取唯一实例（线程安全的懒汉单例）
    static ConnectionPool* instance();

    /// 预建 DB_POOL_MIN 个连接，失败返回 false（已建连接保留，可重试）
    bool initialize();

    /// 从池中取一个可用连接——池空未满则新建，池满返回无效连接
    QSqlDatabase getConnection();

    /// 用完后归还连接，传入无效连接会被静默忽略
    void releaseConnection(const QSqlDatabase &db);

    /// 池首连接是否可用（供 UI 状态指示灯调用）
    bool isConnected();

    /// 当前存活的连接总数（空闲 + 已借出）
    int activeConnections() const;

    /// 关闭所有连接并重置状态
    void closeAll();

private:
    ConnectionPool() = default;
    ~ConnectionPool();
    ConnectionPool(const ConnectionPool&) = delete;
    ConnectionPool& operator=(const ConnectionPool&) = delete;

    /// 建立一条新的 MySQL 连接，成功返回连接名，失败返回空字符串
    QString createConnection();

    QQueue<QString> m_pool;       // 空闲连接名队列（等待被借出）
    QMutex m_mutex;               // 保护 m_pool / m_activeCount / m_initialized
    int m_activeCount  = 0;       // 存活连接总数（空闲 + 已借出）
    bool m_initialized = false;   // 是否已完成预建
};
