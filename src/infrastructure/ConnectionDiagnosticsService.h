#pragma once
#include "domain/DiagnosticsTypes.h"
#include "infrastructure/DeviceManager.h"

class ConnectionDiagnosticsService
{
public:
    ConnectionDiagnostics collect(DeviceManager* dm) const;
};
