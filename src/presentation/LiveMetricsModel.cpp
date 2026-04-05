#include "LiveMetricsModel.h"

LiveMetricsModel::LiveMetricsModel(DiagnosticsOrchestrator* diag, QObject *parent)
    : QObject(parent), m_diag(diag)
{}

void LiveMetricsModel::refresh()
{
    if (!m_diag) return;
    auto snap = m_diag->runDiagnostics();
    m_health = snap.healthScore;
    m_connectionStatus = snap.connection.deviceConnected ? "Connected" : "Disconnected";
    emit updated();
}
