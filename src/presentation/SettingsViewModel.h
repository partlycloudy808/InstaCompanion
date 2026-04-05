#pragma once
#include <QObject>
#include "infrastructure/SettingsService.h"
#include "domain/SecurityPolicy.h"

class SettingsViewModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool localOnly READ localOnly NOTIFY changed)
public:
    SettingsViewModel(SettingsService* settings = nullptr, SecurityPolicy* policy = nullptr, QObject *parent = nullptr)
        : QObject(parent), m_settings(settings), m_policy(policy) {}

    bool localOnly() const { return m_policy ? m_policy->localOnly() : true; }

signals:
    void changed();

private:
    SettingsService* m_settings;
    SecurityPolicy* m_policy;
};
