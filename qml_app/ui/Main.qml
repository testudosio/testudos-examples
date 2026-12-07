import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window
import Testudos.TestApp.Helpers 1.0
import Testudos.TestApp.Pages 1.0

Window {
    id: root
    objectName: "mainWindow"

    width: 1320
    height: 750
    visible: true
    title: qsTr("Testudos Test App")
    color: AppTheme.windowBackground

    property QtObject cppExposedObject: null

    component TestudosTabButton: TabButton {
        id: tabBarComponent

        property bool current: false

        font.bold: true

        background: Rectangle {
            radius: 8
            color: tabBarComponent.current ? "#4f7cff" : "#edf2fb"
            border.width: 1
            border.color: tabBarComponent.current ? "#2f5de0" : "#c5d2ea"
        }

        contentItem: Label {
            text: parent.text
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            color: tabBarComponent.current ? "#ffffff" : "#34435e"
            font.bold: true
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: AppTheme.spacingMd
        spacing: AppTheme.spacingMd

        Label {
            text: qsTr("Test app for E2E scenarios - tabbed layout")
            font.bold: true
            Layout.fillWidth: true
        }

        TabBar {
            id: mainTabBar
            objectName: "mainTabBar"
            Layout.fillWidth: true
            spacing: 8

            background: Rectangle {
                color: "#dfe7f5"
                radius: 10
                border.color: "#c5d2ea"
                border.width: 1
            }

            TestudosTabButton {
                current: mainTabBar.currentIndex === 0
                objectName: "tabButtonsClicks"
                text: qsTr("Buttons")
            }

            TestudosTabButton {
                current: mainTabBar.currentIndex === 1
                objectName: "tabSignals"
                text: qsTr("Signals")
            }

            TestudosTabButton {
                current: mainTabBar.currentIndex === 2
                objectName: "tabInputs"
                text: qsTr("Inputs")
            }

            TestudosTabButton {
                current: mainTabBar.currentIndex === 3
                objectName: "tabObjectSearch"
                text: qsTr("Object Search")
            }

            TestudosTabButton {
                current: mainTabBar.currentIndex === 4
                objectName: "tabMouseDrag"
                text: qsTr("Mouse & Drag")
            }

            TestudosTabButton {
                current: mainTabBar.currentIndex === 5
                objectName: "tabCppProperties"
                text: qsTr("C++ Objects")
            }

            TestudosTabButton {
                current: mainTabBar.currentIndex === 6
                objectName: "tabAutArgs"
                text: qsTr("AUT Args")
            }

            TestudosTabButton {
                current: mainTabBar.currentIndex === 7
                objectName: "tabPopupWindow"
                text: qsTr("Popup & Window")
            }

            TestudosTabButton {
                current: mainTabBar.currentIndex === 8
                objectName: "tabListView"
                text: qsTr("List View")
            }
        }

        StackLayout {
            currentIndex: mainTabBar.currentIndex
            Layout.fillWidth: true
            Layout.fillHeight: true

            ButtonsClicksPage {}
            SignalsPage {}
            InputsPage {}
            ObjectSearchPage {}
            MouseAndDragPage {}
            CppPropertiesPage {
                cppExposedObject: root.cppExposedObject
            }
            AutArgsPage {}
            PopupWindowPage {}
            ListViewPage {}
        }
    }
}
