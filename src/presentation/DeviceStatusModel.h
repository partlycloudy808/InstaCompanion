#pragma once
#include <QObject>
#include "infrastructure/DeviceManager.h"

class DeviceStatusModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool previewActive READ previewActive NOTIFY statusChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY statusChanged)
public:
    explicit DeviceStatusModel(DeviceManager* dm = nullptr, QObject *parent = nullptr);
    bool previewActive() const;
    QString lastError() const;

signals:
    void statusChanged();

private:
    DeviceManager* m_dm;
};
