#pragma once
#include <QObject>
#include <QStringList>
#include <QList>
#include <memory>
#include "domain/ICameraBackend.h"
#include "infrastructure/LogService.h"

class DeviceManager : public QObject
{
    Q_OBJECT
public:
    explicit DeviceManager(const QList<ICameraBackend*> &backends, LogService* log, QObject *parent = nullptr);

    QStringList devices() const { return m_devices; }
    QString activeDevice() const { return m_activeDevice; }
    bool previewActive() const { return m_previewActive; }

    void refresh();
    void selectDevice(const QString &device);
    bool startPreview(const QString &deviceId);
    void stopPreview();
    DeviceStatus status() const { return m_status; }

signals:
    void devicesChanged();
    void activeDeviceChanged();
    void previewStateChanged();

private:
    QList<std::unique_ptr<ICameraBackend>> m_backends;
    LogService* m_log;
    QStringList m_devices;
    QString m_activeDevice;
    bool m_previewActive {false};
    DeviceStatus m_status;
};
