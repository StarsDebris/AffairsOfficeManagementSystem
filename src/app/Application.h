#pragma once
#include <QApplication>

/// 应用程序全局初始化管理器
/// - 负责启动时的一次性设置：加载 QSS 样式表、初始化数据库连接池（后期）
/// - 在 main.cpp 中创建，调用 initialize(app) 后即可销毁
class Application {
public:
    /// 执行全局初始化：加载 RCC 中的 default.qss 样式
    /// @return 始终返回 true（允许离线模式运行）
    bool initialize(QApplication &app);
};
