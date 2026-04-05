#pragma once
#include "domain/ICameraBackend.h"

class Insta360VendorBackend : public ICameraBackend
{
    Q_OBJECT
public:
    explicit Insta360VendorBackend(QObject* parent = nullptr) : ICameraBackend(parent) {}

    QString backendName() const override { return "Insta360VendorStub"; }
    QList<DeviceInfo> enumerateDevices() override { return {}; }
    bool openPreview(const QString &) override { return false; }
    void closePreview() override {}
    DeviceCapabilities capabilities(const QString &) const override { return {}; }
    DeviceStatus currentStatus() const override { DeviceStatus s; s.lastError = "UnsupportedOperation"; return s; }
};
