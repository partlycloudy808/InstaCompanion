#include "ReportExportService.h"
#include <QDir>

ReportExportService::ReportExportService(SettingsService* settings, LogService* log, QObject *parent)
    : QObject(parent), m_settings(settings), m_builder(log)
{
}

bool ReportExportService::exportBundle(const QString &targetDir, const DiagnosticsSnapshot &snapshot, const QString &deviceName)
{
    QDir dir(targetDir);
    if (!dir.exists() && !dir.mkpath(".")) {
        return false;
    }
    return m_builder.writeBundle(targetDir, snapshot, deviceName);
}
