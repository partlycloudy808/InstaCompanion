import QtQuick
import QtQuick.Controls

Pane {
    Column {
        anchors.fill: parent
        spacing: 10
        Label { text: "Preview and metrics" }
        Label { text: "Active device: " + (appController.activeDevice || "None") }
        Row {
            spacing: 8
            Button { text: "Start Preview"; onClicked: appController.startPreview() }
            Button { text: "Stop Preview"; onClicked: appController.stopPreview() }
        }
        Button { text: "Refresh Metrics"; onClicked: appController.metricsModel.refresh() }
        Label { text: "Health score: " + appController.metricsModel.healthScore }
        Label { text: "Connection: " + appController.metricsModel.connectionStatus }
    }
}
