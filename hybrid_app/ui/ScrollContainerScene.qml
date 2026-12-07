import QtQuick
import QtQuick.Controls

Rectangle {
    id: scRoot
    objectName: "scRoot"
    color: "#bfd0ee"
    width: 400
    height: 300

    property int clicks: 0

    Column {
        anchors.centerIn: parent
        spacing: 8

        Button {
            id: scButton
            objectName: "scButton"
            text: "QML button"
            onClicked: scRoot.clicks++
        }

        Text {
            id: scCounter
            objectName: "scCounter"
            text: "Clicks: " + scRoot.clicks
        }
    }
}
