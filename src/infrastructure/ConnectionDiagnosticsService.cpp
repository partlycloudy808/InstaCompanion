#include "ConnectionDiagnosticsService.h"

ConnectionDiagnostics ConnectionDiagnosticsService::collect(DeviceManager* dm) const
{
    ConnectionDiagnostics c;
    c.deviceConnected = !dm->activeDevice().isEmpty();
    c.deviceId = dm->activeDevice();
    c.deviceName = dm->activeDevice();
    c.lastError = dm->status().lastError;
    return c;
}
