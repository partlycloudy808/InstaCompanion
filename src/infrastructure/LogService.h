#pragma once
#include <QObject>
#include <QLoggingCategory>
#include <QFile>
#include <QDir>

class LogService : public QObject
{
    Q_OBJECT
public:
    explicit LogService(QObject *parent = nullptr);
    void info(const QString &msg);
    void warn(const QString &msg);
    QString logFilePath() const { return m_logFile.fileName(); }

private:
    QFile m_logFile;
    QString m_logPath;
    void rotateIfNeeded();
};
