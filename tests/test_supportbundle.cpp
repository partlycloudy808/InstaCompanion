#include <QtTest>
#include "infrastructure/SupportBundleBuilder.h"
#include "infrastructure/LogService.h"

class TestSupportBundle : public QObject
{
    Q_OBJECT
private slots:
    void writesManifest()
    {
        LogService log;
        SupportBundleBuilder builder(&log);
        DiagnosticsSnapshot snap;
        snap.healthScore = 50;
        auto dir = QDir::temp().filePath("support-bundle-test");
        QDir(dir).removeRecursively();
        QVERIFY(builder.writeBundle(dir, snap, "Demo"));
        QFile manifest(dir + "/manifest.json");
        QVERIFY(manifest.exists());
    }
};

QTEST_MAIN(TestSupportBundle)
#include "test_supportbundle.moc"
