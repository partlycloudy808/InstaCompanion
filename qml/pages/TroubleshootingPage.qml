import QtQuick
import QtQuick.Controls

Pane {
    Column {
        anchors.fill: parent
        spacing: 12
        Label { text: "Troubleshooting Checklist" }
        Label { text: "• Check USB cable and port\n• Ensure permissions are granted\n• Restart the camera\n• Try the fake demo backend if no camera is present" }
        Button { text: "Re-run diagnostics"; onClicked: appController.refreshDevices() }
    }
}
