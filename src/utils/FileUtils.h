#pragma once
#include <QString>

class FileUtils {
public:
    /// 文件或目录是否存在
    static bool exists(const QString& path);
    /// 读取整个文件内容（UTF-8）
    static QString readAll(const QString& path);
};