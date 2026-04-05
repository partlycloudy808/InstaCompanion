#pragma once
#include "domain/ICameraBackend.h"
#include <QCamera>
#include <QCameraDevice>
#include <QMediaDevices>
#include <QMediaCaptureSession>

class GenericUvcBackend : public ICameraBackend
{
    Q_OBJECT
public:
    explicit GenericUvcBackend(QObject* parent = nullptr);
    QString backendName() const override { return "GenericUVC"; }

    QList<DeviceInfo> enumerateDevices() override;
    bool openPreview(const QString &deviceId) override;
    void closePreview() override;
    DeviceCapabilities capabilities(const QString &deviceId) const override;
    DeviceStatus currentStatus() const override;

private:
    QCamera *m_camera {nullptr};
    QMediaCaptureSession m_session;
    DeviceStatus m_status;
};
