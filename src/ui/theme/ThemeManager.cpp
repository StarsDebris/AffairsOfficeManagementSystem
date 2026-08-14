#include "ThemeManager.h"

#include <QApplication>
#include <QDebug>
#include <QFile>
#include <QStyle>
#include <QWidget>

namespace {

QString loadTemplate()
{
#ifdef UI_DEV_THEME
    // 阶段 2 启用：从源码目录磁盘加载，改模板无需重新编译
    const QString path = QStringLiteral(UI_DEV_THEME);
    QFile file(path);
#else
    QFile file(":/styles/template.qss");
#endif
    if (!file.open(QFile::ReadOnly)) {
        qWarning() << "主题模版加载失败：" << file.fileName();
        return {};
    }
    return QString::fromUtf8(file.readAll());
}

// 浅色令牌表（键 = 模板里的 @token@ 名字；值 = 实际颜色/字号/间距）
QMap<QString, QString> lightTokens()
{
    return {
        // { "primary", "#1976D2" },
        { "primary", "#3F51B5" },
        { "primary-hover", "#1565C0" },
        { "primary-pressed", "#0D47A1" },
        { "danger-hover", "#D32F2F" },
        { "on-primary", "#FFFFFF" },
        { "background", "#F5F5F5" },
        { "surface", "#FFFFFF" },
        { "border", "#E0E0E0" },
        { "text-primary", "#212121" },
        { "text-secondary", "#424242" },
        { "text-muted", "#757575" },
        { "success", "#43A047" },
        { "danger", "#E53935" },
        { "selection-bg", "#BBDEFB" },
        { "selection-text", "#212121" },
        { "header-bg", "#1976D2" },
        { "row-hover", "#F5F5F5" },
        { "btn-secondary-bg", "#E0E0E0" },
        { "btn-secondary-text", "#424242" },
        { "panel-bg", "#EEEEEE" },
        { "scroll-handle", "#BDBDBD" },
        { "scroll-handle-hover", "#9E9E9E" },
        { "ghost-hover", "#BDBDBD" },
        { "warning-bg", "#FFF3E0" },
        { "warning-text", "#757575" },
        { "danger-soft-bg", "#FBE9E7" },
        { "danger-soft-text", "#C62828" },
        { "danger-soft-hover", "#FFCCBC" },
        { "font-xs", "12px" },
        { "font-sm", "13px" },
        { "font-md", "14px" },
        { "font-lg", "16px" },
        { "font-xl", "20px" },
        { "font-brand", "26px" },
        { "font-brand-lg", "28px" },
        { "space-xs", "4px" },
        { "space-sm", "8px" },
        { "space-md", "12px" },
        { "space-lg", "16px" },
        { "space-xl", "24px" },
        { "radius-sm", "4px" },
        { "radius-md", "8px" },
        { "radius-lg", "12px" },
    };
}

} // namespace

ThemeManager& ThemeManager::instance()
{
    static ThemeManager tm; // 函数内 static：首次调用时创建一次，C++11 起线程安全
    return tm;
}

void ThemeManager::applyTheme(ThemeMode mode)
{
    m_mode = mode;
    setTokensFor(mode);
    qApp->setStyleSheet(render()); // 设到全局：一次调用，所有控件重算样式
    qDebug() << "主题已应用:" << (mode == ThemeMode::Dark ? "dark" : "light");
}

QString ThemeManager::color(const QString& token)
{
    return instance().m_tokens.value(token); // value() 查不到返回空串，不崩溃
}

void ThemeManager::restyle(QWidget* widget)
{
    if (!widget)
        return;

    widget->style()->unpolish(widget); // 卸下旧样式
    widget->style()->polish(widget);   // 重新匹配样式表(能看到新属性)
    widget->update();                  // 触发重绘
}

ThemeManager::ThemeManager(QObject* parent) : QObject(parent) {}

void ThemeManager::setTokensFor(ThemeMode mode)
{
    Q_UNUSED(mode); // 阶段 4 在这里按 mode 选 dark/light 表
    m_tokens = lightTokens();
}

QString ThemeManager::render() const
{
    QString qss = loadTemplate();
    for (auto it = m_tokens.cbegin(); it != m_tokens.cend(); ++it) {
        qss.replace("@" + it.key() + "@", it.value());
    }
    return qss;
}
