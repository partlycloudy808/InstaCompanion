import QtQuick
import QtQuick.Controls

Pane {
    Column {
        anchors.fill: parent
        spacing: 12
        Label { text: "Connected Device: " + (appController.activeDevice || "None") }
        Label { text: "Health Score: " + appController.healthScore }
        Button { text: "Refresh Devices"; onClicked: appController.refreshDevices() }
    }
}
