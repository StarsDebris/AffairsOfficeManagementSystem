#pragma once

#include <QString>

class PasswordUtils {
public:
    // 返回 SHA256 的十六进制小写字符串，与数据库存储格式一致
    static QString hash(const QString& plain);
};