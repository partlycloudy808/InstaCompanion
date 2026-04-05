import QtQuick
import QtQuick.Controls

Pane {
    Column {
        anchors.fill: parent
        spacing: 8
        Label { text: "Security Defaults" }
        CheckBox { text: "Local-only mode"; checked: true; enabled: false }
        CheckBox { text: "Telemetry disabled"; checked: true; enabled: false }
        CheckBox { text: "Remote API disabled"; checked: true; enabled: false }
    }
}
