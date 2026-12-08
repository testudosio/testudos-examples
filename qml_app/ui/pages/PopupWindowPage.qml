import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Testudos.TestApp.Components 1.0

ScrollView {
    id: root
    objectName: "pagePopupWindow"

    clip: true

    Row {
        spacing: 10

        Button {
            id: popupButton
            objectName: "openPopupButton"

            text: "Open Popup"

            onClicked: popup.open()
        }

        Button {
            id: windowButton
            objectName: "openWindowButton"

            text: "Open Window"

            onClicked: window.show()
        }
    }

    Window {
        id: window
        objectName: "window"

        width: 500
        height: 500

        Column {
            anchors.centerIn: parent

            spacing: 10

            Text {
                id: buttonFontPixelSizeText
                objectName: "buttonFontPixelSizeText"

                text: "Button pixel size: " + bigButton.font.pixelSize
            }

            CustomButton {
                id: bigButton
                objectName: "bigButton"

                anchors.horizontalCenter: parent.horizontalCenter

                text: "bigButton"
                font.pixelSize: 10

                onClicked: bigButton.font.pixelSize = 30
            }

            Button {
                id: closeWindowButton
                objectName: "closeWindowButton"

                anchors.horizontalCenter: parent.horizontalCenter

                text: "close Window"

                onClicked: window.close()
            }
        }
    }

    Popup {
        id: popup
        objectName: "popup"

        anchors.centerIn: parent

        width: 500
        height: 500

        background: Rectangle {
            color: "white"
            border {
                color: "black"
                width: 2
            }
        }

        contentItem: Item {
            Column {
                anchors.centerIn: parent

                spacing: 10

                Row {
                    spacing: 10

                    Button {
                        id: counterButton
                        objectName: "counterButton"

                        property int clickCount: 0

                        width: 200
                        height: 80

                        text: "default"

                        onClicked: counterButton.clickCount += 1
                    }

                    Text {
                        id: counterText
                        objectName: "counterText"

                        anchors.verticalCenter: parent.verticalCenter

                        text: "Button clicked: " + counterButton.clickCount
                    }
                }

                Button {
                    id: closePopupButton
                    objectName: "closePopupButton"

                    anchors.horizontalCenter: parent.horizontalCenter

                    text: "close Popup"

                    onClicked: popup.close()
                }
            }
        }
    }
}
