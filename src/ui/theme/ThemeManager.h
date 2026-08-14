#pragma once

#include <QMap>
#include <QObject>
#include <QString>

class QWidget;

class ThemeManager : public QObject {
    Q_OBJECT
public:
    enum class ThemeMode { Light, Dark, System };

    static ThemeManager& instance();

    void applyTheme(ThemeMode mode);
    ThemeMode mode() const { return m_mode; }

    static QString color(const QString& token);
    static void restyle(QWidget* widget);

private:
    explicit ThemeManager(QObject* parent = nullptr);

    QString render() const;
    void setTokensFor(ThemeMode mode);

    QMap<QString, QString> m_tokens;
    ThemeMode m_mode = ThemeMode::Light;
};