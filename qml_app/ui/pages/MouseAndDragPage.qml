import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Testudos.TestApp.Components 1.0

ScrollView {
    id: root
    objectName: "pageMouseAndDrag"

    clip: true

    property int doubleClickTestCount: 0
    property int hoverEnterCount: 0

    ColumnLayout {
        width: root.availableWidth
        spacing: 12

        TestSection {
            titleText: qsTr("Synthetic mouse input")
            descriptionText: qsTr("Double-click and hover are counted in labels for E2E assertions.")

            Rectangle {
                color: "#e0e0e0"
                radius: 4
                Layout.preferredWidth: 200
                Layout.preferredHeight: 54

                MouseArea {
                    objectName: "doubleClickZone"
                    anchors.fill: parent

                    onDoubleClicked: {
                        root.doubleClickTestCount += 1
                    }
                }
            }

            Label {
                objectName: "doubleClickCountLabel"
                text: qsTr("Double clicks: ") + root.doubleClickTestCount
            }

            Rectangle {
                color: "#ddeeff"
                radius: 4
                Layout.preferredWidth: 200
                Layout.preferredHeight: 54

                MouseArea {
                    objectName: "hoverZone"
                    anchors.fill: parent
                    hoverEnabled: true

                    onEntered: {
                        root.hoverEnterCount += 1
                    }
                }
            }

            Label {
                objectName: "hoverEnterCountLabel"
                text: qsTr("Hover enters: ") + root.hoverEnterCount
            }
        }

        TestSection {
            titleText: qsTr("Draggable square playground")
            descriptionText: qsTr("Drag the square inside the playfield and verify the updated position label. The right target marker is fixed and must not move.")

            Rectangle {
                id: dragPlayfield
                objectName: "dragPlayfield"
                Layout.fillWidth: true
                Layout.preferredHeight: 180
                color: "#f4f4f4"
                border.width: 2
                border.color: "#666"

                Item {
                    id: draggableSquare
                    objectName: "draggableSquare"
                    width: 40
                    height: 40
                    x: 16
                    y: Math.max(0, (parent.height - height) / 2)

                    Rectangle {
                        anchors.fill: parent
                        color: "#e74c3c"
                        radius: 4
                    }

                    MouseArea {
                        anchors.fill: parent
                        drag.target: parent
                        drag.axis: Drag.XAndYAxis
                        drag.minimumX: 0
                        drag.maximumX: Math.max(0, parent.parent.width - parent.width)
                        drag.minimumY: 0
                        drag.maximumY: Math.max(0, parent.parent.height - parent.height)
                    }
                }

                Rectangle {
                    objectName: "dragRightTarget"
                    width: 18
                    height: 18
                    radius: 9
                    color: "#9aa4b2"
                    anchors.right: parent.right
                    anchors.rightMargin: 10
                    anchors.verticalCenter: parent.verticalCenter
                }
            }

            Label {
                objectName: "draggableSquarePositionLabel"
                text: qsTr("Square position: ") + Math.round(draggableSquare.x) + qsTr(", ") + Math.round(draggableSquare.y)
            }
        }
    }
}
