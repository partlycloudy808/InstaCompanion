#pragma once
#include "domain/DiagnosticsTypes.h"
#include "infrastructure/DeviceManager.h"

class StreamMonitorService
{
public:
    StreamDiagnostics collect(DeviceManager* dm) const;
};
