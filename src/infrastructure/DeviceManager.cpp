#include "DeviceManager.h"

DeviceManager::DeviceManager(const QList<ICameraBackend*> &backends, LogService* log, QObject *parent)
    : QObject(parent), m_log(log)
{
    for (auto* b : backends) {
        m_backends.emplace_back(b);
    }
}

void DeviceManager::refresh()
{
    m_devices.clear();
    for (auto &backend : m_backends) {
        auto list = backend->enumerateDevices();
        for (const auto &info : list)
            m_devices << info.name;
    }
    m_devices.removeDuplicates();
    if (m_activeDevice.isEmpty() && !m_devices.isEmpty())
        m_activeDevice = m_devices.first();
    emit devicesChanged();
    emit activeDeviceChanged();
}

void DeviceManager::selectDevice(const QString &device)
{
    if (m_devices.contains(device) && m_activeDevice != device) {
        m_activeDevice = device;
        emit activeDeviceChanged();
    }
}

bool DeviceManager::startPreview(const QString &deviceId)
{
    for (auto &backend : m_backends) {
        auto list = backend->enumerateDevices();
        for (const auto &info : list) {
            if (info.name == deviceId || info.id == deviceId) {
                m_previewActive = backend->openPreview(info.id.isEmpty() ? info.name : info.id);
                emit previewStateChanged();
                m_status = backend->currentStatus();
                return m_previewActive;
            }
        }
    }
    return false;
}

void DeviceManager::stopPreview()
{
    for (auto &backend : m_backends)
        backend->closePreview();
    m_previewActive = false;
    emit previewStateChanged();
}
