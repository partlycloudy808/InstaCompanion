#pragma once
#include "domain/ICameraBackend.h"

class FakeCameraBackend : public ICameraBackend
{
    Q_OBJECT
public:
    explicit FakeCameraBackend(QObject* parent = nullptr) : ICameraBackend(parent) {}

    QString backendName() const override { return "FakeBackend"; }

    QList<DeviceInfo> enumerateDevices() override
    {
        return {
            {"demo-1", "Demo Camera", "DemoCorp", "VirtualCam"},
            {"insta360-stub", "Insta360 Link (stub)", "Insta360", "Link"},
            {"usb-webcam", "USB Webcam", "Generic", "UVC"}
        };
    }

    bool openPreview(const QString &) override { return true; }
    void closePreview() override {}

    DeviceCapabilities capabilities(const QString &) const override
    {
        DeviceCapabilities c; c.supportsPreview = true; return c;
    }

    DeviceStatus currentStatus() const override
    {
        DeviceStatus s; s.connected = true; return s;
    }
};
