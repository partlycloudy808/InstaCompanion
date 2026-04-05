#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariant>
#include <optional>

#include "domain/DeviceInfo.h"

class ICameraBackend : public QObject
{
    Q_OBJECT
public:
    using QObject::QObject;
    virtual ~ICameraBackend() = default;

    virtual QString backendName() const = 0;
    virtual QList<DeviceInfo> enumerateDevices() = 0;
    virtual bool openPreview(const QString &deviceId) = 0;
    virtual void closePreview() = 0;
    virtual DeviceCapabilities capabilities(const QString &deviceId) const = 0;
    virtual DeviceStatus currentStatus() const = 0;
};
