#include "StreamMonitorService.h"

StreamDiagnostics StreamMonitorService::collect(DeviceManager* dm) const
{
    StreamDiagnostics s;
    s.previewActive = dm->previewActive();
    s.framesRendered = 0;
    s.framesDropped = 0;
    s.timeToFirstFrameMs = s.previewActive ? 50 : 0;
    s.lastError = dm->status().lastError;
    return s;
}
