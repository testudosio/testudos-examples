import QtQuick
import QtQuick.Controls

Rectangle {
    id: cvRoot
    objectName: "cvRoot"
    color: "#bfd0ee"
    width: 400
    height: 300

    property int clicks: 0

    Column {
        anchors.centerIn: parent
        spacing: 8

        Button {
            id: cvButton
            objectName: "cvButton"
            text: "QML button"
            onClicked: cvRoot.clicks++
        }

        TextField {
            id: cvTextField
            objectName: "cvTextField"
            width: 200
            placeholderText: "Type here"
        }

        Text {
            id: cvCounter
            objectName: "cvCounter"
            text: "Clicks: " + cvRoot.clicks
        }
    }

    // Closed, so only lookups reach it: a Popup is not a QQuickItem.
    Popup {
        id: cvPopup
        objectName: "cvPopup"

        Label {
            id: cvPopupLabel
            objectName: "cvPopupLabel"
            text: "Popup text"
        }
    }
}
