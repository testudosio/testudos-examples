import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Testudos.TestApp.Components 1.0

ScrollView {
    id: root
    objectName: "pageButtonsClicks"

    clip: true

    property bool primaryButtonIsGreen: true
    property int primaryButtonClickCountValue: 0
    property int secondaryButtonClickCountValue: 0
    property int coordinateButtonClickCountValue: 0
    property color customButtonColor: "#7b8ba3"
    property color twinByNameColor: "#7b8ba3"
    property color twinByIdColor: "#7b8ba3"

    ColumnLayout {
        width: root.availableWidth
        spacing: 12

        TestSection {
            titleText: qsTr("Testing 3 button clicks")
            descriptionText: qsTr("Click primary and secondary buttons and verify the visible click counters.")

            Button {
                objectName: "primaryButton"
                text: qsTr("primary")
                Layout.preferredWidth: 220

                background: Rectangle {
                    objectName: "primaryButtonBackground"
                    color: root.primaryButtonIsGreen ? "green" : "steelblue"
                    radius: 4
                }

                onClicked: {
                    root.primaryButtonIsGreen = !root.primaryButtonIsGreen
                    root.primaryButtonClickCountValue += 1
                }
            }

            Label {
                objectName: "primaryButtonClickCount"
                text: qsTr("Primary: ") + root.primaryButtonClickCountValue
            }

            Button {
                objectName: "secondaryButton"
                text: qsTr("secondary")
                Layout.preferredWidth: 220

                onClicked: {
                    root.secondaryButtonClickCountValue += 1
                }
            }

            Label {
                objectName: "secondaryButtonClickCount"
                text: qsTr("Secondary: ") + root.secondaryButtonClickCountValue
            }
        }

        TestSection {
            titleText: qsTr("Coordinates click target")
            descriptionText: qsTr("Click this target by coordinates and verify its counter.")

            Button {
                objectName: "coordinateClickButton"
                text: qsTr("Coordinate target")
                Layout.preferredWidth: 220

                onClicked: {
                    root.coordinateButtonClickCountValue += 1
                }
            }

            Label {
                objectName: "coordinateButtonClickCount"
                text: qsTr("Coordinate: ") + root.coordinateButtonClickCountValue
            }
        }

        TestSection {
            titleText: qsTr("Custom QML element")
            descriptionText: qsTr("This is a custom QML component. Click it to change its color and confirm interaction with a custom element.")

            CustomButton {
                id: customSpyButton
                objectName: "customSpyButton"
                Layout.preferredWidth: 220

                background: Rectangle {
                    color: root.customButtonColor
                    radius: 4
                }

                onClicked: {
                    root.customButtonColor = "#f59e0b"
                }
            }

            Label {
                objectName: "customButtonColorStatusLabel"
                text: qsTr("Custom button color: %1").arg(root.customButtonColor)
                Layout.fillWidth: true
            }
        }

        TestSection {
            titleText: qsTr("Twin buttons found by objectName vs id")
            descriptionText: qsTr("Find one twin by objectName and the second by id, then change their colors to confirm you targeted the correct object.")

            Label {
                text: qsTr("`twinByName` is expected to be found by objectName.")
                Layout.fillWidth: true
            }

            Label {
                text: qsTr("`twinById` is expected to be found by id.")
                Layout.fillWidth: true
            }

            RowLayout {
                spacing: 10
                Layout.fillWidth: true

                Button {
                    objectName: "twinByName"
                    text: qsTr("Twin by objectName")
                    Layout.preferredWidth: 240
                    Layout.fillWidth: true

                    background: Rectangle {
                        color: root.twinByNameColor
                        radius: 4
                    }

                    onClicked: {
                        root.twinByNameColor = "#32b768"
                    }
                }

                Button {
                    objectName: "twinById"
                    text: qsTr("Twin by id")
                    Layout.preferredWidth: 220
                    Layout.fillWidth: true

                    background: Rectangle {
                        color: root.twinByIdColor
                        radius: 4
                    }

                    onClicked: {
                        root.twinByIdColor = "#4f7cff"
                    }
                }
            }

            Label {
                objectName: "twinColorStatusLabel"
                text: qsTr("Color change status: objectName=%1, id=%2").arg(root.twinByNameColor).arg(root.twinByIdColor)
                Layout.fillWidth: true
            }
        }
    }
}
