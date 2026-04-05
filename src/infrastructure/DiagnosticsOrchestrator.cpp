#include "DiagnosticsOrchestrator.h"
#include <QDateTime>

DiagnosticsOrchestrator::DiagnosticsOrchestrator(DeviceManager* deviceManager, QObject *parent)
    : QObject(parent), m_deviceManager(deviceManager)
{}

DiagnosticsSnapshot DiagnosticsOrchestrator::runDiagnostics()
{
    DiagnosticsSnapshot snap;
    snap.timestamp = QDateTime::currentDateTimeUtc();
    snap.connection = m_connection.collect(m_deviceManager);
    snap.stream = m_stream.collect(m_deviceManager);
    snap.image = m_image.collect();
    snap.tracking = m_tracking.collect();
    snap.environment = m_env.collect();
    snap.healthScore = m_health.calculate(80, snap.connection.deviceConnected);
    return snap;
}
