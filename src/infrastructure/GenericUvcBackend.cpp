#include "GenericUvcBackend.h"
#include <QDebug>

GenericUvcBackend::GenericUvcBackend(QObject* parent)
    : ICameraBackend(parent)
{
}

QList<DeviceInfo> GenericUvcBackend::enumerateDevices()
{
    QList<DeviceInfo> list;
    const auto devices = QMediaDevices::videoInputs();
    for (const auto &d : devices) {
        DeviceInfo info;
        info.id = d.id();
        info.name = d.description();
        info.manufacturer = d.description();
        info.model = d.description();
        list.append(info);
    }
    return list;
}

bool GenericUvcBackend::openPreview(const QString &deviceId)
{
    closePreview();
    const auto devices = QMediaDevices::videoInputs();
    auto it = std::find_if(devices.begin(), devices.end(), [&](const QCameraDevice &d){ return d.id() == deviceId || d.description() == deviceId; });
    if (it == devices.end()) {
        m_status.lastError = "Device not found";
        return false;
    }
    m_camera = new QCamera(*it);
    m_session.setCamera(m_camera);
    m_camera->start();
    m_status.connected = true;
    m_status.activeDeviceId = it->id();
    m_status.lastError.clear();
    return true;
}

void GenericUvcBackend::closePreview()
{
    if (m_camera) {
        m_camera->stop();
        delete m_camera;
        m_camera = nullptr;
    }
    m_status.connected = false;
}

DeviceCapabilities GenericUvcBackend::capabilities(const QString &) const
{
    DeviceCapabilities c;
    c.supportsPreview = true;
    return c;
}

DeviceStatus GenericUvcBackend::currentStatus() const
{
    return m_status;
}
