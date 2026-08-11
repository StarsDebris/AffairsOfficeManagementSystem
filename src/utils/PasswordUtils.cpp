#include "PasswordUtils.h"

#include <QCryptographicHash>

QString PasswordUtils::hash(const QString& plain)
{
    return QCryptographicHash::hash(plain.toUtf8(), QCryptographicHash::Sha256).toHex();
}
