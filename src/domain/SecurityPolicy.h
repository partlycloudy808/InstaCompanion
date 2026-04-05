#pragma once

#include <QObject>

class SecurityPolicy : public QObject
{
    Q_OBJECT
public:
    explicit SecurityPolicy(QObject *parent = nullptr) : QObject(parent) {}

    bool localOnly() const { return true; }
    bool telemetryEnabled() const { return false; }
    bool remoteApiEnabled() const { return false; }
    bool supportUploadEnabled() const { return false; }
};
