#pragma once

#include <QObject>
#include <QPermission>
#include <QCameraPermission>
#include <QMicrophonePermission>

class PermissionService : public QObject
{
    Q_OBJECT
public:
    explicit PermissionService(QObject *parent = nullptr) : QObject(parent) {}

    bool ensureCameraPermission();
    bool ensureMicrophonePermission();
};
