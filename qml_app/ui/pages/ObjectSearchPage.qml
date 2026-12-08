import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Testudos.TestApp.Components 1.0

ScrollView {
    id: root
    objectName: "pageObjectSearch"

    clip: true
    property bool typeLookupFound: false
    property bool textLookupFound: false

    ColumnLayout {
        width: root.availableWidth
        spacing: 12

        TestSection {
            titleText: qsTr("Type and text lookup targets")
            descriptionText: qsTr("Use one target to find by type and one target to find by visible text. Tests also update their colors after lookup.")

            Button {
                id: typeLookupButton
                objectName: "okButton"
                text: root.typeLookupFound ? qsTr("Find by type (Found!)") : qsTr("Find by type")
                Layout.preferredWidth: 180

                onClicked: {
                    root.typeLookupFound = true
                }

                background: Rectangle {
                    color: root.typeLookupFound ? "#2e7d32" : "#7b8ba3"
                    radius: 4
                }
            }

            Rectangle {
                objectName: "globalTextLabel"
                Layout.preferredWidth: 180
                Layout.preferredHeight: typeLookupButton.implicitHeight
                Layout.minimumHeight: typeLookupButton.implicitHeight
                Layout.maximumHeight: typeLookupButton.implicitHeight
                radius: 4
                color: root.textLookupFound ? "#2e7d32" : "#7b8ba3"
                property alias text: globalTextLabelText.text

                TapHandler {
                    onTapped: {
                        root.textLookupFound = true
                    }
                }

                Label {
                    id: globalTextLabelText
                    anchors.centerIn: parent
                    text: root.textLookupFound ? qsTr("Find By Text (Found!)") : qsTr("Find By Text")
                    color: "#ffffff"
                }
            }
        }

        TestSection {
            titleText: qsTr("Children targets")
            descriptionText: qsTr("These two labels are direct children of childrenContainer. Tests can update their colors to confirm exact object resolution.")

            Item {
                objectName: "childrenContainer"
                Layout.fillWidth: true
                height: 40

                Label {
                    objectName: "childOne"
                    text: qsTr("ChildOne (left)")
                    color: "#7b8ba3"
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                }

                Label {
                    objectName: "childTwo"
                    text: qsTr("ChildTwo (right)")
                    color: "#7b8ba3"
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                }
            }
        }

        TestSection {
            titleText: qsTr("List-like item targets")
            descriptionText: qsTr("Nested labels inside myList are searched by item text. This demonstrates nested object lookup inside an item container.")

            Item {
                objectName: "myList"
                Layout.fillWidth: true
                height: 60

                Label {
                    objectName: "itemSettings"
                    text: qsTr("SettingsCardItem")
                    color: "#7b8ba3"
                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.margins: 4
                }

                Label {
                    objectName: "itemOther"
                    text: qsTr("OtherBadgeItem")
                    color: "#7b8ba3"
                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.margins: 24
                }
            }
        }
    }
}
