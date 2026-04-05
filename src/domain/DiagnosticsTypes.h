#pragma once

#include <QString>
#include <QDateTime>
#include <optional>

struct ConnectionDiagnostics
{
    bool deviceConnected = false;
    QString deviceId;
    QString deviceName;
    QString lastError;
};

struct StreamDiagnostics
{
    bool previewActive = false;
    int framesRendered = 0;
    int framesDropped = 0;
    int timeToFirstFrameMs = 0;
    QString lastError;
};

struct ImageDiagnostics
{
    QString focusStatus;
    QString exposureStatus;
    QString lightingStatus;
};

struct TrackingDiagnostics
{
    QString status; // stub
};

struct EnvironmentDiagnostics
{
    QString ambientLight;
    QString temperature;
};

struct DiagnosticsSnapshot
{
    QDateTime timestamp;
    ConnectionDiagnostics connection;
    StreamDiagnostics stream;
    ImageDiagnostics image;
    TrackingDiagnostics tracking;
    EnvironmentDiagnostics environment;
    int healthScore = 0;
};
