#include "DeviceStatusModel.h"

DeviceStatusModel::DeviceStatusModel(DeviceManager* dm, QObject *parent)
    : QObject(parent), m_dm(dm)
{
    if (m_dm) {
        QObject::connect(m_dm, &DeviceManager::previewStateChanged, this, &DeviceStatusModel::statusChanged);
        QObject::connect(m_dm, &DeviceManager::activeDeviceChanged, this, &DeviceStatusModel::statusChanged);
    }
}

bool DeviceStatusModel::previewActive() const
{
    return m_dm && m_dm->previewActive();
}

QString DeviceStatusModel::lastError() const
{
    return m_dm ? m_dm->status().lastError : QString{};
}
