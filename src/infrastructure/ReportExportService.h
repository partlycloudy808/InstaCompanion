#pragma once
#include <QObject>
#include "infrastructure/SupportBundleBuilder.h"
#include "infrastructure/SettingsService.h"

class ReportExportService : public QObject
{
    Q_OBJECT
public:
    explicit ReportExportService(SettingsService* settings, LogService* log, QObject *parent = nullptr);

    bool exportBundle(const QString &targetDir, const DiagnosticsSnapshot &snapshot, const QString &deviceName);

private:
    SettingsService* m_settings;
    SupportBundleBuilder m_builder;
};
