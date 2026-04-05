#pragma once
#include <QObject>
#include "infrastructure/DiagnosticsOrchestrator.h"

class LiveMetricsModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int healthScore READ healthScore NOTIFY updated)
    Q_PROPERTY(QString connectionStatus READ connectionStatus NOTIFY updated)
public:
    explicit LiveMetricsModel(DiagnosticsOrchestrator* diag = nullptr, QObject *parent = nullptr);
    Q_INVOKABLE void refresh();

    int healthScore() const { return m_health; }
    QString connectionStatus() const { return m_connectionStatus; }

signals:
    void updated();

private:
    DiagnosticsOrchestrator* m_diag;
    int m_health {0};
    QString m_connectionStatus;
};
