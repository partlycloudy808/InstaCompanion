#include "LogService.h"
#include <QStandardPaths>

static constexpr qint64 kMaxLogSize = 256 * 1024;

LogService::LogService(QObject *parent)
    : QObject(parent)
{
    const auto path = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    QDir().mkpath(path);
    m_logPath = path + "/app.log";
    m_logFile.setFileName(m_logPath);
    m_logFile.open(QIODevice::Append | QIODevice::Text);
}

void LogService::info(const QString &msg)
{
    rotateIfNeeded();
    m_logFile.write((msg + "\n").toUtf8());
    m_logFile.flush();
}

void LogService::warn(const QString &msg)
{
    rotateIfNeeded();
    m_logFile.write(("WARN: " + msg + "\n").toUtf8());
    m_logFile.flush();
}

void LogService::rotateIfNeeded()
{
    if (m_logFile.size() < kMaxLogSize)
        return;
    m_logFile.close();
    QFile::remove(m_logPath + ".1");
    QFile::rename(m_logPath, m_logPath + ".1");
    m_logFile.setFileName(m_logPath);
    m_logFile.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text);
}
