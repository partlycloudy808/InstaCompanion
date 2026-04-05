#include <QtTest>
#include "infrastructure/DiagnosticsOrchestrator.h"
#include "infrastructure/DeviceManager.h"
#include "infrastructure/FakeCameraBackend.h"
#include "infrastructure/LogService.h"

class TestDiagnostics : public QObject
{
    Q_OBJECT
private slots:
    void aggregates()
    {
        LogService log;
        QList<ICameraBackend*> backends{new FakeCameraBackend()};
        DeviceManager dm(backends, &log);
        dm.refresh();
        DiagnosticsOrchestrator diag(&dm);
        auto snap = diag.runDiagnostics();
        QVERIFY(snap.healthScore >= 0);
    }
};

QTEST_MAIN(TestDiagnostics)
#include "test_diagnostics.moc"
