#pragma once
#include <QObject>
#include <QDir>
#include <QJsonObject>
#include "infrastructure/RedactionService.h"
#include "infrastructure/LogService.h"
#include "domain/DiagnosticsTypes.h"

class SupportBundleBuilder : public QObject
{
    Q_OBJECT
public:
    explicit SupportBundleBuilder(LogService* log, QObject *parent = nullptr);

    bool writeBundle(const QString &directory, const DiagnosticsSnapshot &snapshot, const QString &activeDevice);

private:
    LogService* m_log;
    bool writeManifest(const QString &directory, const DiagnosticsSnapshot &snapshot, const QString &activeDevice);
    bool copyRedactedLog(const QString &directory);
};
