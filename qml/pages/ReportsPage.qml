import QtQuick
import QtQuick.Controls

Pane {
    Column {
        anchors.fill: parent
        spacing: 8

        Label { text: "Report Preview" }

        TextArea {
            width: parent.width
            height: parent.height - 40
            readOnly: true
            text: appController.exportReportPreview()
        }
    }
}
