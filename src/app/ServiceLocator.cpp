#include "ServiceLocator.h"
#include "infrastructure/FakeCameraBackend.h"
#include "infrastructure/GenericUvcBackend.h"
#include "infrastructure/Insta360VendorBackend.h"

ServiceLocator::ServiceLocator()
{
    m_securityPolicy = std::make_unique<SecurityPolicy>();
    m_networkPolicy = std::make_unique<NetworkSecurityPolicy>();
    m_permissionService = std::make_unique<PermissionService>();
    m_settingsService = std::make_unique<SettingsService>();
    m_logService = std::make_unique<LogService>();

    // Backends owned by DeviceManager
    QList<ICameraBackend*> backends;
    backends.append(new GenericUvcBackend());
    backends.append(new FakeCameraBackend());
    backends.append(new Insta360VendorBackend());
    m_deviceManager = std::make_unique<DeviceManager>(backends, m_logService.get());

    m_diagnostics = std::make_unique<DiagnosticsOrchestrator>(m_deviceManager.get());
    m_reportExport = std::make_unique<ReportExportService>(m_settingsService.get(), m_logService.get());
}
