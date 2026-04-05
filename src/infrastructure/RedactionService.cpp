#include "RedactionService.h"
#include <QRegularExpression>

QString RedactionService::redact(QString input)
{
    QString result = std::move(input);

    result.replace(
        QRegularExpression(QStringLiteral(R"((?<![\w.+-])[A-Z0-9._%+-]+@[A-Z0-9.-]+\.[A-Z]{2,}(?![\w.-]))"),
                           QRegularExpression::CaseInsensitiveOption),
        QStringLiteral("<redacted-email>"));

    result.replace(
        QRegularExpression(QStringLiteral(R"(\b(?:25[0-5]|2[0-4]\d|1?\d?\d)(?:\.(?:25[0-5]|2[0-4]\d|1?\d?\d)){3}\b)")),
        QStringLiteral("[IP_REDACTED]"));

    result.replace(
        QRegularExpression(QStringLiteral(R"(/Users/[^/\s]+)")),
        QStringLiteral("/Users/[USER_REDACTED]"));

    result.replace(
        QRegularExpression(QStringLiteral(R"(\b[A-Z0-9]{10,12}\b)")),
        QStringLiteral("[ID_REDACTED]"));

    return result;
}
