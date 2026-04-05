#include <QtTest>
#include "infrastructure/HealthScoreCalculator.h"

class TestHealthScore : public QObject
{
    Q_OBJECT
private slots:
    void basic()
    {
        HealthScoreCalculator calc;
        QCOMPARE(calc.calculate(80, true), 80);
        QCOMPARE(calc.calculate(80, false), 55);
    }

    void clampsInputBeforePenalty()
    {
        HealthScoreCalculator calc;
        QCOMPARE(calc.calculate(120, true), 100);
        QCOMPARE(calc.calculate(120, false), 75);
    }

    void clampsToLowerBound()
    {
        HealthScoreCalculator calc;
        QCOMPARE(calc.calculate(-10, true), 0);
        QCOMPARE(calc.calculate(-10, false), 0);
    }
};

QTEST_MAIN(TestHealthScore)
#include "test_healthscore.moc"
