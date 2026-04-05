import QtQuick
import QtQuick.Controls

Pane {
    Column {
        anchors.fill: parent
        spacing: 8
        ListView {
            anchors.fill: parent
            model: appController.deviceModel
            delegate: Button {
                required property string name
                text: name
                onClicked: appController.selectDevice(name)
            }
        }
    }
}
