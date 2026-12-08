import QtQuick
import QtQuick.Controls

Rectangle {
    id: qwRoot
    objectName: "qwRoot"
    color: "#bfd0ee"
    width: 400
    height: 300

    property int clicks: 0

    Column {
        anchors.centerIn: parent
        spacing: 8

        Button {
            id: qwButton
            objectName: "qwButton"
            text: "QML button"
            onClicked: qwRoot.clicks++
        }

        TextField {
            id: qwTextField
            objectName: "qwTextField"
            width: 200
            placeholderText: "Type here"
        }

        Text {
            id: qwCounter
            objectName: "qwCounter"
            text: "Clicks: " + qwRoot.clicks
        }
    }
}
