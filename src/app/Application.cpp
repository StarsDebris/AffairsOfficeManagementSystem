// =================================================================
// Application.cpp —— 全局初始化实现
// =================================================================

#include "Application.h"
#include "ui/theme/ThemeManager.h"

#include <QDebug>

bool Application::initialize(QApplication& app)
{
    // 启动时先应用主题：让所有控件从第一帧起就是正确颜色
    ThemeManager::instance().applyTheme(ThemeManager::ThemeMode::Light);
    qDebug() << "应用程序初始化完成";
    return true;
}
