// =================================================================
// main.cpp —— 应用程序入口
// =================================================================

#include "app/Application.h"
#include "database/qsql_mysql_p.h"
#include "ui/MainWindow.h"

#include <QApplication>
#include <QSqlDatabase>
#include <QSqlDriver>
#include <QtGlobal>

int main(int argc, char* argv[])
{
    qputenv("QT_QPA_PLATFORM", "windows:darkmode=0");  // 关掉系统暗色跟随，避免 label 文字不可见
    QApplication app(argc, argv);

    // ★ 手动注册 MySQL 驱动——Qt 6 共享 DLL 版不能走 Q_IMPORT_PLUGIN
    QSqlDatabase::registerSqlDriver("QMYSQL", new QSqlDriverCreator<QMYSQLDriver>);

    app.setApplicationName("DutyScheduler");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("StudentAffairsOffice");

    Application dutyApp;
    dutyApp.initialize(app); // 加载 QSS 样式表

    MainWindow window;
    window.show(); // 显示主窗口

    return app.exec(); // 进入 Qt 事件循环
}
