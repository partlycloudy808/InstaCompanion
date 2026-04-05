#pragma once

#include <memory>
#include "domain/SecurityPolicy.h"
#include "domain/NetworkSecurityPolicy.h"
#include "infrastructure/DeviceManager.h"
#include "infrastructure/PermissionService.h"
#include "infrastructure/SettingsService.h"
#include "infrastructure/DiagnosticsOrchestrator.h"
#include "infrastructure/LogService.h"
#include "infrastructure/ReportExportService.h"

class ServiceLocator
{
public:
    ServiceLocator();

    SecurityPolicy* securityPolicy() { return m_securityPolicy.get(); }
    NetworkSecurityPolicy* networkSecurityPolicy() { return m_networkPolicy.get(); }
    DeviceManager* deviceManager() { return m_deviceManager.get(); }
    PermissionService* permissionService() { return m_permissionService.get(); }
    SettingsService* settingsService() { return m_settingsService.get(); }
    DiagnosticsOrchestrator* diagnostics() { return m_diagnostics.get(); }
    LogService* logService() { return m_logService.get(); }
    ReportExportService* reportExport() { return m_reportExport.get(); }

private:
    std::unique_ptr<SecurityPolicy> m_securityPolicy;
    std::unique_ptr<NetworkSecurityPolicy> m_networkPolicy;
    std::unique_ptr<DeviceManager> m_deviceManager;
    std::unique_ptr<PermissionService> m_permissionService;
    std::unique_ptr<SettingsService> m_settingsService;
    std::unique_ptr<DiagnosticsOrchestrator> m_diagnostics;
    std::unique_ptr<LogService> m_logService;
    std::unique_ptr<ReportExportService> m_reportExport;
};
