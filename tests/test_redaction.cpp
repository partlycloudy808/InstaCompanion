#include <QtTest>
#include "infrastructure/RedactionService.h"

class TestRedaction : public QObject
{
    Q_OBJECT
private slots:
    void email()
    {
        const auto out = RedactionService::redact("user@example.com");
        QVERIFY(out.contains("<redacted-email>"));
    }
};

QTEST_MAIN(TestRedaction)
#include "test_redaction.moc"
