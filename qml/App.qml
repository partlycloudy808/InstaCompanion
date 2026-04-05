import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Insta360LinkDiagnostics

ApplicationWindow {
    width: 1100
    height: 720
    visible: true
    title: appController.appName

    header: ToolBar {
        contentHeight: titleRow.implicitHeight + 16

        Row {
            id: titleRow
            spacing: 12
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: parent.left
            anchors.leftMargin: 12

            Label { text: appController.appName; font.pixelSize: 20 }
            Label { text: appController.localOnly ? "Local-only mode enabled" : "Network enabled" }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        TabBar {
            id: tabs
            Layout.fillWidth: true

            TabButton { text: "Overview" }
            TabButton { text: "Devices" }
            TabButton { text: "Live Diagnostics" }
            TabButton { text: "Troubleshooting" }
            TabButton { text: "Reports" }
            TabButton { text: "Settings" }
        }

        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: tabs.currentIndex

            OverviewPage {}
            DevicesPage {}
            LiveDiagnosticsPage {}
            TroubleshootingPage {}
            ReportsPage {}
            SettingsPage {}
        }
    }
}
