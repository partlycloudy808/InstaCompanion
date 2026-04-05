#include "SupportBundleBuilder.h"
#include <QFile>
#include <QSaveFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDateTime>
#include <QStandardPaths>

SupportBundleBuilder::SupportBundleBuilder(LogService* log, QObject *parent)
    : QObject(parent), m_log(log)
{}

bool SupportBundleBuilder::writeBundle(const QString &directory, const DiagnosticsSnapshot &snapshot, const QString &activeDevice)
{
    QDir dir(directory);
    if (!dir.exists() && !dir.mkpath("."))
        return false;
    if (!writeManifest(directory, snapshot, activeDevice))
        return false;
    return copyRedactedLog(directory);
}

bool SupportBundleBuilder::writeManifest(const QString &directory, const DiagnosticsSnapshot &snapshot, const QString &activeDevice)
{
    QJsonObject manifest;
    manifest["app"] = "Insta360 Link Diagnostics Qt";
    manifest["device"] = activeDevice;
    manifest["healthScore"] = snapshot.healthScore;
    manifest["timestamp"] = snapshot.timestamp.toString(Qt::ISODate);
    manifest["connectionStatus"] = snapshot.connection.deviceName;

    QSaveFile file(directory + "/manifest.json");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;
    file.write(QJsonDocument(manifest).toJson(QJsonDocument::Indented));
    return file.commit();
}

bool SupportBundleBuilder::copyRedactedLog(const QString &directory)
{
    QFile in(m_log->logFilePath());
    if (!in.open(QIODevice::ReadOnly | QIODevice::Text))
        return true; // not fatal
    QString content = QString::fromUtf8(in.readAll());
    QString redacted = RedactionService::redact(content);
    QSaveFile out(directory + "/log.txt");
    if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
        return false;
    out.write(redacted.toUtf8());
    return out.commit();
}
