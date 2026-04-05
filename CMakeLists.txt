cmake_minimum_required(VERSION 3.21)
project(Insta360LinkDiagnosticsQt LANGUAGES CXX)

# Optional Apple Silicon tuning without forcing all platforms to build as macOS/arm64.
if(APPLE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "13.0" CACHE STRING "Minimum macOS deployment target" FORCE)
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm64|aarch64)$")
        set(CMAKE_OSX_ARCHITECTURES "arm64" CACHE STRING "macOS architectures" FORCE)
        add_compile_options(-march=armv8-a+neon)
    endif()
endif()

# Fix Qt Policy QTP0001 / CMP0127
if(POLICY CMP0127)
    cmake_policy(SET CMP0127 NEW)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick Qml Multimedia Network Test)

qt_standard_project_setup()

qt_add_executable(${PROJECT_NAME}
    src/app/main.cpp
    src/app/AppController.h
    src/app/AppController.cpp
    src/app/NavigationController.h
    src/app/NavigationController.cpp
    src/app/ServiceLocator.h
    src/app/ServiceLocator.cpp

    src/domain/ICameraBackend.h
    src/domain/DeviceInfo.h
    src/domain/DiagnosticsTypes.h
    src/domain/SecurityPolicy.h
    src/domain/NetworkSecurityPolicy.h

    src/infrastructure/DeviceManager.h
    src/infrastructure/DeviceManager.cpp
    src/infrastructure/FakeCameraBackend.h
    src/infrastructure/FakeCameraBackend.cpp
    src/infrastructure/GenericUvcBackend.h
    src/infrastructure/GenericUvcBackend.cpp
    src/infrastructure/Insta360VendorBackend.h
    src/infrastructure/Insta360VendorBackend.cpp
    src/infrastructure/PermissionService.h
    src/infrastructure/PermissionService.cpp
    src/infrastructure/SettingsService.h
    src/infrastructure/SettingsService.cpp
    src/infrastructure/LogService.h
    src/infrastructure/LogService.cpp
    src/infrastructure/SupportBundleBuilder.h
    src/infrastructure/SupportBundleBuilder.cpp
    src/infrastructure/ReportExportService.h
    src/infrastructure/ReportExportService.cpp
    src/infrastructure/DiagnosticsOrchestrator.h
    src/infrastructure/DiagnosticsOrchestrator.cpp
    src/infrastructure/ConnectionDiagnosticsService.h
    src/infrastructure/ConnectionDiagnosticsService.cpp
    src/infrastructure/StreamMonitorService.h
    src/infrastructure/StreamMonitorService.cpp
    src/infrastructure/ImageDiagnosticsService.h
    src/infrastructure/ImageDiagnosticsService.cpp
    src/infrastructure/TrackingDiagnosticsService.h
    src/infrastructure/TrackingDiagnosticsService.cpp
    src/infrastructure/EnvironmentDiagnosticsService.h
    src/infrastructure/EnvironmentDiagnosticsService.cpp
    src/infrastructure/RedactionService.h
    src/infrastructure/RedactionService.cpp
    src/infrastructure/HealthScoreCalculator.h
    src/infrastructure/HealthScoreCalculator.cpp

    src/presentation/DeviceListModel.h
    src/presentation/DeviceListModel.cpp
    src/presentation/DeviceStatusModel.h
    src/presentation/DeviceStatusModel.cpp
    src/presentation/LiveMetricsModel.h
    src/presentation/LiveMetricsModel.cpp
    src/presentation/DiagnosticsIssueListModel.h
    src/presentation/DiagnosticsIssueListModel.cpp
    src/presentation/SettingsViewModel.h
    src/presentation/SettingsViewModel.cpp
    src/presentation/ReportHistoryModel.h
    src/presentation/ReportHistoryModel.cpp
)

qt_add_qml_module(${PROJECT_NAME}
    URI Insta360LinkDiagnostics
    VERSION 1.0
    QML_FILES
        qml/App.qml
        qml/pages/OverviewPage.qml
        qml/pages/DevicesPage.qml
        qml/pages/LiveDiagnosticsPage.qml
        qml/pages/TroubleshootingPage.qml
        qml/pages/ReportsPage.qml
        qml/pages/SettingsPage.qml
)

target_include_directories(${PROJECT_NAME} PRIVATE src)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Quick
        Qt6::Qml
        Qt6::Multimedia
        Qt6::Network
)

# Test Targets
macro(add_diagnostics_test test_name file)
    add_executable(${test_name} tests/${file})
    target_include_directories(${test_name} PRIVATE src)
    target_link_libraries(${test_name} PRIVATE Qt6::Core Qt6::Test)
endmacro()

add_diagnostics_test(test_redaction test_redaction.cpp)
target_sources(test_redaction PRIVATE src/infrastructure/RedactionService.cpp)

add_diagnostics_test(test_healthscore test_healthscore.cpp)
target_sources(test_healthscore PRIVATE src/infrastructure/HealthScoreCalculator.cpp)

add_diagnostics_test(test_settings test_settingsservice.cpp)
target_sources(test_settings PRIVATE src/infrastructure/SettingsService.cpp)

add_diagnostics_test(test_devicemanager test_devicemanager.cpp)
target_sources(test_devicemanager PRIVATE
    src/infrastructure/DeviceManager.cpp
    src/infrastructure/FakeCameraBackend.cpp
    src/infrastructure/GenericUvcBackend.cpp
    src/infrastructure/Insta360VendorBackend.cpp
)
target_link_libraries(test_devicemanager PRIVATE Qt6::Multimedia)

add_diagnostics_test(test_diagnostics test_diagnostics.cpp)
target_sources(test_diagnostics PRIVATE
    src/infrastructure/DiagnosticsOrchestrator.cpp
    src/infrastructure/ConnectionDiagnosticsService.cpp
    src/infrastructure/StreamMonitorService.cpp
    src/infrastructure/ImageDiagnosticsService.cpp
    src/infrastructure/TrackingDiagnosticsService.cpp
    src/infrastructure/EnvironmentDiagnosticsService.cpp
    src/infrastructure/HealthScoreCalculator.cpp
)

add_diagnostics_test(test_supportbundle test_supportbundle.cpp)
target_sources(test_supportbundle PRIVATE src/infrastructure/SupportBundleBuilder.cpp src/infrastructure/RedactionService.cpp src/infrastructure/LogService.cpp)

enable_testing()
add_test(NAME test_redaction COMMAND test_redaction)
add_test(NAME test_healthscore COMMAND test_healthscore)
add_test(NAME test_settings COMMAND test_settings)
add_test(NAME test_devicemanager COMMAND test_devicemanager)
add_test(NAME test_diagnostics COMMAND test_diagnostics)
add_test(NAME test_supportbundle COMMAND test_supportbundle)
