#include "AppController.h"
#include <QStringList>

AppController::AppController(QObject *parent)
    : QObject(parent)
    , m_deviceModel(m_services.deviceManager())
    , m_metricsModel(m_services.diagnostics())
    , m_settingsViewModel(m_services.settingsService(), m_services.securityPolicy())
{
    connect(m_services.deviceManager(), &DeviceManager::activeDeviceChanged, this, &AppController::activeDeviceChanged);
    connect(m_services.deviceManager(), &DeviceManager::activeDeviceChanged, this, &AppController::healthScoreChanged);
    connect(m_services.deviceManager(), &DeviceManager::devicesChanged, this, &AppController::healthScoreChanged);
    connect(&m_metricsModel, &LiveMetricsModel::updated, this, &AppController::healthScoreChanged);

    refreshDevices();
}

QString AppController::appName() const
{
    return QStringLiteral("Insta360 Link Diagnostics Qt");
}

bool AppController::localOnly() const
{
    return m_settingsViewModel.localOnly();
}

QString AppController::activeDevice() const
{
    return m_services.deviceManager()->activeDevice();
}

int AppController::healthScore() const
{
    return m_metricsModel.healthScore();
}

void AppController::refreshDevices()
{
    m_services.deviceManager()->refresh();
    m_metricsModel.refresh();
}

void AppController::selectDevice(const QString &device)
{
    m_services.deviceManager()->selectDevice(device);
    m_metricsModel.refresh();
}

bool AppController::startPreview()
{
    const bool started = m_services.deviceManager()->startPreview(activeDevice());
    m_metricsModel.refresh();
    return started;
}

void AppController::stopPreview()
{
    m_services.deviceManager()->stopPreview();
    m_metricsModel.refresh();
}

QString AppController::exportReportPreview() const
{
    const auto snapshot = m_services.diagnostics()->runDiagnostics();
    QStringList lines;
    lines << QStringLiteral("Application: %1").arg(appName());
    lines << QStringLiteral("Mode: %1").arg(localOnly() ? QStringLiteral("Local-only") : QStringLiteral("Network-enabled"));
    lines << QStringLiteral("Active device: %1").arg(activeDevice().isEmpty() ? QStringLiteral("None") : activeDevice());
    lines << QStringLiteral("Health score: %1").arg(snapshot.healthScore);
    lines << QStringLiteral("Connection: %1").arg(snapshot.connection.deviceConnected ? QStringLiteral("Connected") : QStringLiteral("Disconnected"));
    if (!snapshot.connection.deviceName.isEmpty()) {
        lines << QStringLiteral("Reported device: %1").arg(snapshot.connection.deviceName);
    }
    if (!snapshot.connection.lastError.isEmpty()) {
        lines << QStringLiteral("Last error: %1").arg(snapshot.connection.lastError);
    }
    lines << QStringLiteral("Preview active: %1").arg(snapshot.stream.previewActive ? QStringLiteral("Yes") : QStringLiteral("No"));
    lines << QStringLiteral("Frames rendered: %1").arg(snapshot.stream.framesRendered);
    lines << QStringLiteral("Frames dropped: %1").arg(snapshot.stream.framesDropped);
    lines << QStringLiteral("Time to first frame (ms): %1").arg(snapshot.stream.timeToFirstFrameMs);
    lines << QStringLiteral("Image focus: %1").arg(snapshot.image.focusStatus);
    lines << QStringLiteral("Image exposure: %1").arg(snapshot.image.exposureStatus);
    lines << QStringLiteral("Image lighting: %1").arg(snapshot.image.lightingStatus);
    lines << QStringLiteral("Tracking: %1").arg(snapshot.tracking.status);
    lines << QStringLiteral("Ambient light: %1").arg(snapshot.environment.ambientLight);
    lines << QStringLiteral("Temperature: %1").arg(snapshot.environment.temperature);
    return lines.join('\n');
}
