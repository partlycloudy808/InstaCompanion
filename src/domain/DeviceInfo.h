#pragma once

#include <QString>

struct DeviceInfo
{
    QString id;
    QString name;
    QString manufacturer;
    QString model;
};

struct DeviceCapabilities
{
    bool supportsPreview = false;
    bool supportsFocus = false;
    bool supportsExposure = false;
    bool supportsTracking = false;
};

struct DeviceStatus
{
    bool connected = false;
    QString activeDeviceId;
    QString lastError;
};
