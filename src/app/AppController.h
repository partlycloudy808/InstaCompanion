#pragma once
#include <QObject>
#include <QStringList>
#include "app/ServiceLocator.h"
#include "infrastructure/HealthScoreCalculator.h"
#include "presentation/DeviceListModel.h"
#include "presentation/LiveMetricsModel.h"
#include "presentation/SettingsViewModel.h"

class AppController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString appName READ appName CONSTANT)
    Q_PROPERTY(bool localOnly READ localOnly NOTIFY localOnlyChanged)
    Q_PROPERTY(QString activeDevice READ activeDevice NOTIFY activeDeviceChanged)
    Q_PROPERTY(int healthScore READ healthScore NOTIFY healthScoreChanged)
    Q_PROPERTY(DeviceListModel* deviceModel READ deviceModel CONSTANT)
    Q_PROPERTY(LiveMetricsModel* metricsModel READ metricsModel CONSTANT)
    Q_PROPERTY(SettingsViewModel* settingsViewModel READ settingsViewModel CONSTANT)

public:
    explicit AppController(QObject *parent = nullptr);

    QString appName() const;
    bool localOnly() const;
    QString activeDevice() const;
    int healthScore() const;

    DeviceListModel* deviceModel() { return &m_deviceModel; }
    LiveMetricsModel* metricsModel() { return &m_metricsModel; }
    SettingsViewModel* settingsViewModel() { return &m_settingsViewModel; }

    Q_INVOKABLE void refreshDevices();
    Q_INVOKABLE void selectDevice(const QString &device);
    Q_INVOKABLE bool startPreview();
    Q_INVOKABLE void stopPreview();
    Q_INVOKABLE QString exportReportPreview() const;

signals:
    void localOnlyChanged();
    void activeDeviceChanged();
    void healthScoreChanged();

private:
    ServiceLocator m_services;
    DeviceListModel m_deviceModel;
    LiveMetricsModel m_metricsModel;
    SettingsViewModel m_settingsViewModel;
};
