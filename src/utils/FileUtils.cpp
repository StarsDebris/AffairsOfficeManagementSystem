#include "FileUtils.h"

#include <QFile>
#include <QTextStream>

bool FileUtils::exists(const QString& path)
{
    return QFile::exists(path);
}

QString FileUtils::readAll(const QString& path)
{
    QFile file(path);
    if (!file.open(QFile::ReadOnly | QFile::Text))
        return {};

    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    return in.readAll();
}
