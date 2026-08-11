// =================================================================
// Application.cpp —— 全局初始化实现
// =================================================================

#include "Application.h"
#include <QFile>
#include <QDebug>

bool Application::initialize(QApplication &app)
{
    // 从 Qt 资源系统（RCC）加载样式表，路径以 :/ 开头
    QFile qss(":/styles/default.qss");
    if (qss.open(QFile::ReadOnly)) {
        app.setStyleSheet(qss.readAll());   // 全局应用 QSS
        qss.close();
        qDebug() << "QSS 样式已加载";
    } else {
        qWarning() << "未找到样式文件 :/styles/default.qss，使用默认样式";
    }

    qDebug() << "应用程序初始化完成";
    return true;
}
