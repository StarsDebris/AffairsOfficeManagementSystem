// =================================================================
// DbConfig.cpp —— 数据库连接配置实现
// =================================================================

#include "DbConfig.h"
#include "utils/Constants.h"

#include <QCoreApplication>
#include <QSettings>

QString DbConfig::iniPath()
{
    return QCoreApplication::applicationDirPath() + "/config.ini";
}

QString DbConfig::host()
{
    QSettings s(iniPath(), QSettings::IniFormat);
    return s.value("database/host", Constants::DB_HOST).toString();
}

int DbConfig::port()
{
    QSettings s(iniPath(), QSettings::IniFormat);
    return s.value("database/port", Constants::DB_PORT).toInt();
}

QString DbConfig::database()
{
    QSettings s(iniPath(), QSettings::IniFormat);
    return s.value("database/database", Constants::DB_NAME).toString();
}

QString DbConfig::user()
{
    QSettings s(iniPath(), QSettings::IniFormat);
    return s.value("database/user", Constants::DB_USER).toString();
}

QString DbConfig::password()
{
    QSettings s(iniPath(), QSettings::IniFormat);
    return s.value("database/password", Constants::DB_PASSWORD).toString();
}
