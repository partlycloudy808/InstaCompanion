#include "PermissionService.h"
#include <QGuiApplication>

bool PermissionService::ensureCameraPermission()
{
#if QT_CONFIG(permissions)
    QCameraPermission perm;
    const auto status = qApp->checkPermission(perm);
    if (status == Qt::PermissionStatus::Granted)
        return true;
    if (status == Qt::PermissionStatus::Denied)
        return false;

    qApp->requestPermission(perm, this, [](const QPermission &) {});
    return false;
#else
    return true; // fallback for platforms without permission API
#endif
}

bool PermissionService::ensureMicrophonePermission()
{
#if QT_CONFIG(permissions)
    QMicrophonePermission perm;
    const auto status = qApp->checkPermission(perm);
    if (status == Qt::PermissionStatus::Granted)
        return true;
    if (status == Qt::PermissionStatus::Denied)
        return false;

    qApp->requestPermission(perm, this, [](const QPermission &) {});
    return false;
#else
    return true;
#endif
}
