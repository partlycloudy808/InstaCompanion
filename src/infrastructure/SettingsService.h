#pragma once
#include <QObject>
#include <QSettings>
#include <QSaveFile>
#include <QJsonDocument>
#include <QJsonObject>

class SettingsService : public QObject
{
    Q_OBJECT
public:
    explicit SettingsService(QObject *parent = nullptr);

    QVariant value(const QString &key, const QVariant &def = {}) const;
    void setValue(const QString &key, const QVariant &val);

    bool writeJsonAtomic(const QString &path, const QJsonObject &obj);

private:
    QSettings m_settings;
};
