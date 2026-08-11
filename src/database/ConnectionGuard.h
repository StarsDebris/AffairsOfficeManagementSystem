// =================================================================
// ConnectionGuard.h —— 数据库连接 RAII 守卫
// =================================================================
// 设计意图：消除 DAO 函数中"每条 return 路径都要手动 releaseConnection()"的遗漏风险
// - 构造时从 ConnectionPool 取一条连接，析构时自动归还
// - 禁止拷贝（= delete）：两个 guard 持有同一条连接会导致双重归还
//
// 用法：
//   ConnectionGuard guard;
//   if (!guard.isValid()) return {};
//   QSqlQuery query(guard.db());
//   // ... 正常写逻辑，任意 return 都安全，guard 自动还连接
// =================================================================

#pragma once
#include <QSqlDatabase>

class ConnectionGuard {
public:
    /// 从池中取一条连接（可能获取失败：池满或未初始化）
    ConnectionGuard();
    /// 若持有的连接有效，自动归还到池中
    ~ConnectionGuard();

    /// 返回底层 QSqlDatabase 引用，供 QSqlQuery 绑定
    QSqlDatabase& db();
    /// 持有的连接是否有效
    bool isValid() const;

    ConnectionGuard(const ConnectionGuard&) = delete;
    ConnectionGuard& operator=(const ConnectionGuard&) = delete;

private:
    QSqlDatabase m_db;  // 持有的连接，析构时归还
};
