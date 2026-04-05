#include "SettingsService.h"

SettingsService::SettingsService(QObject *parent)
    : QObject(parent),
      m_settings("Insta360", "LinkDiagnostics")
{}

QVariant SettingsService::value(const QString &key, const QVariant &def) const
{
    return m_settings.value(key, def);
}

void SettingsService::setValue(const QString &key, const QVariant &val)
{
    m_settings.setValue(key, val);
}

bool SettingsService::writeJsonAtomic(const QString &path, const QJsonObject &obj)
{
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;
    QJsonDocument doc(obj);
    file.write(doc.toJson(QJsonDocument::Indented));
    return file.commit();
}
