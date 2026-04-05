#include "EnvironmentDiagnosticsService.h"

EnvironmentDiagnostics EnvironmentDiagnosticsService::collect() const
{
    EnvironmentDiagnostics e;
    e.ambientLight = "Unknown";
    e.temperature = "Unknown";
    return e;
}
