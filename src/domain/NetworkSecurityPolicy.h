#pragma once

#include <QObject>

class NetworkSecurityPolicy : public QObject
{
    Q_OBJECT
public:
    explicit NetworkSecurityPolicy(QObject *parent = nullptr) : QObject(parent) {}

    bool networkingEnabled() const { return false; } // placeholder for future TLS-only policy
};
