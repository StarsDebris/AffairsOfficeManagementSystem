// =================================================================
// DbConfig.h —— 数据库连接配置（运行时读取 config.ini）
// =================================================================
// 为什么需要它：
//   连接参数（host/密码）不再编译进 exe，而是从 exe 同目录的
//   config.ini 读取。部署时用户改文本即可，无需重新编译。
//   文件不存在或某项缺失时，回退到 Constants.h 里的默认值。
// =================================================================

#pragma once
#include <QString>

class DbConfig {
public:
    /// config.ini 的完整路径（与可执行文件同目录）
    static QString iniPath();

    static QString host();
    static int     port();
    static QString database();
    static QString user();
    static QString password();
};
