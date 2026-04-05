#include <QtTest>
#include "infrastructure/SettingsService.h"

class TestSettingsService : public QObject
{
    Q_OBJECT
private slots:
    void atomicWrite()
    {
        SettingsService svc;
        QJsonObject obj{{"key", "value"}};
        auto path = QDir::temp().filePath("settings_atomic.json");
        QVERIFY(svc.writeJsonAtomic(path, obj));
        QFile f(path);
        QVERIFY(f.open(QIODevice::ReadOnly));
        auto read = QJsonDocument::fromJson(f.readAll()).object();
        QCOMPARE(read.value("key").toString(), QString("value"));
    }
};

QTEST_MAIN(TestSettingsService)
#include "test_settingsservice.moc"
