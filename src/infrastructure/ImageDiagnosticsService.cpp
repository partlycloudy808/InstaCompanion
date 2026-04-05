#include "ImageDiagnosticsService.h"

ImageDiagnostics ImageDiagnosticsService::collect() const
{
    ImageDiagnostics img;
    img.focusStatus = "TODO: focus analyzer";
    img.exposureStatus = "TODO: exposure analyzer";
    img.lightingStatus = "TODO: lighting heuristic";
    return img;
}
