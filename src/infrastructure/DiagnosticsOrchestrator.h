#pragma once
#include <QObject>
#include "domain/DiagnosticsTypes.h"
#include "infrastructure/HealthScoreCalculator.h"
#include "infrastructure/ConnectionDiagnosticsService.h"
#include "infrastructure/StreamMonitorService.h"
#include "infrastructure/ImageDiagnosticsService.h"
#include "infrastructure/TrackingDiagnosticsService.h"
#include "infrastructure/EnvironmentDiagnosticsService.h"
#include "infrastructure/DeviceManager.h"

class DiagnosticsOrchestrator : public QObject
{
    Q_OBJECT
public:
    explicit DiagnosticsOrchestrator(DeviceManager* deviceManager, QObject *parent = nullptr);
    DiagnosticsSnapshot runDiagnostics();

private:
    DeviceManager* m_deviceManager;
    ConnectionDiagnosticsService m_connection;
    StreamMonitorService m_stream;
    ImageDiagnosticsService m_image;
    TrackingDiagnosticsService m_tracking;
    EnvironmentDiagnosticsService m_env;
    HealthScoreCalculator m_health;
};
