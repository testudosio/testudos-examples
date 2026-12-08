import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Testudos.TestApp.Components 1.0

ScrollView {
    id: root
    objectName: "pageListView"

    clip: true

    property int selectedIndex: -1

    ColumnLayout {
        width: root.availableWidth
        spacing: 12

        TestSection {
            titleText: qsTr("ListView with delegates")
            descriptionText: qsTr("Each delegate has a title, a subtitle and a checkbox, all with object names. Use it to check spy mode on repeated items.")

            Label {
                objectName: "listSelectedLabel"
                text: qsTr("Selected: ") + (root.selectedIndex < 0 ? qsTr("none") : root.selectedIndex)
            }

            ListView {
                id: listView
                objectName: "testListView"

                Layout.fillWidth: true
                Layout.preferredHeight: 320
                clip: true
                spacing: 4

                ScrollBar.vertical: ScrollBar {}

                model: ListModel {
                    id: listModel
                    ListElement { title: "Alpha"; subtitle: "First item" }
                    ListElement { title: "Bravo"; subtitle: "Second item" }
                    ListElement { title: "Charlie"; subtitle: "Third item" }
                    ListElement { title: "Delta"; subtitle: "Fourth item" }
                    ListElement { title: "Echo"; subtitle: "Fifth item" }
                    ListElement { title: "Foxtrot"; subtitle: "Sixth item" }
                    ListElement { title: "Golf"; subtitle: "Seventh item" }
                    ListElement { title: "Hotel"; subtitle: "Eighth item" }
                    ListElement { title: "India"; subtitle: "Ninth item" }
                    ListElement { title: "Juliett"; subtitle: "Tenth item" }
                }

                delegate: Rectangle {
                    id: delegateRoot
                    objectName: "listDelegate" + index

                    required property int index
                    required property string title
                    required property string subtitle

                    width: ListView.view.width
                    height: 56
                    radius: 6
                    color: root.selectedIndex === index ? "#dbe7ff" : "#f5f8fd"
                    border.color: "#c5d2ea"

                    MouseArea {
                        anchors.fill: parent
                        objectName: "listDelegateArea" + delegateRoot.index
                        onClicked: root.selectedIndex = delegateRoot.index
                    }

                    RowLayout {
                        anchors.fill: parent
                        anchors.margins: 8
                        spacing: 12

                        ColumnLayout {
                            spacing: 0
                            Layout.fillWidth: true

                            Label {
                                objectName: "listDelegateTitle" + delegateRoot.index
                                text: delegateRoot.title
                                font.bold: true
                                Layout.fillWidth: true
                            }

                            Label {
                                objectName: "listDelegateSubtitle" + delegateRoot.index
                                text: delegateRoot.subtitle
                                color: "#7b8ba3"
                                Layout.fillWidth: true
                            }
                        }

                        CheckBox {
                            objectName: "listDelegateCheck" + delegateRoot.index
                            text: qsTr("Done")
                            Layout.preferredWidth: 90
                        }
                    }
                }
            }

            Label {
                objectName: "listCountLabel"
                text: qsTr("Items: ") + listView.count
            }
        }
    }
}
