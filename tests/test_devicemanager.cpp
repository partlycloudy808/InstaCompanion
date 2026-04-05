#include <QtTest>
#include "infrastructure/DeviceManager.h"
#include "infrastructure/FakeCameraBackend.h"
#include "infrastructure/GenericUvcBackend.h"
#include "infrastructure/Insta360VendorBackend.h"
#include "infrastructure/LogService.h"

class TestDeviceManager : public QObject
{
    Q_OBJECT
private slots:
    void selectsFirstAvailable()
    {
        LogService log;
        QList<ICameraBackend*> backends{new FakeCameraBackend()};
        DeviceManager dm(backends, &log);
        dm.refresh();
        QVERIFY(!dm.activeDevice().isEmpty());
    }
};

QTEST_MAIN(TestDeviceManager)
#include "test_devicemanager.moc"
