import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window
import Testudos.TestApp.Components 1.0

ScrollView {
    id: root
    objectName: "pageInputs"

    clip: true
    property color valueSetColor: "#0d47a1"
    property color valueUnsetColor: "#7b8ba3"

    function focusItemLabel(item) {
        if (!item) {
            return "<none>"
        }
        if (item.objectName && item.objectName.length > 0) {
            return item.objectName
        }
        return String(item)
    }

    ColumnLayout {
        width: root.availableWidth
        spacing: 12

        TestSection {
            titleText: qsTr("Input fields and focus")
            descriptionText: qsTr("Tests type text and verify focus changes. We also demo Ctrl+A, Ctrl+X from one field, and Ctrl+V into another field.")

            TextField {
                objectName: "mainTextField"
                placeholderText: qsTr("Main text")
                activeFocusOnTab: true
                color: text.length > 0 ? root.valueSetColor : root.valueUnsetColor
                Layout.preferredWidth: 420
                Layout.alignment: Qt.AlignHCenter
            }

            TextField {
                objectName: "secondaryTextField"
                placeholderText: qsTr("Secondary text")
                activeFocusOnTab: true
                color: text.length > 0 ? root.valueSetColor : root.valueUnsetColor
                Layout.preferredWidth: 420
                Layout.alignment: Qt.AlignHCenter
            }

            TextField {
                id: keyboardTextInput
                objectName: "textInput"
                placeholderText: qsTr("Ctrl+A, Ctrl+X source field")
                activeFocusOnTab: true
                color: text.length > 0 ? root.valueSetColor : root.valueUnsetColor
                Layout.preferredWidth: 420
                Layout.alignment: Qt.AlignHCenter
            }

            TextField {
                id: pasteTargetInput
                objectName: "textPasteInput"
                placeholderText: qsTr("Ctrl+V target field")
                activeFocusOnTab: true
                color: text.length > 0 ? root.valueSetColor : root.valueUnsetColor
                Layout.preferredWidth: 420
                Layout.alignment: Qt.AlignHCenter
            }

            Label {
                objectName: "textInputValueLabel"
                text: qsTr("TextInput value: ") + keyboardTextInput.text
            }

            Label {
                objectName: "pasteInputValueLabel"
                text: qsTr("Paste target value: ") + pasteTargetInput.text
            }

            Label {
                objectName: "activeFocusObjectNameLabel"
                text: qsTr("Active focus: ") + root.focusItemLabel(Window.activeFocusItem)
            }
        }

        TestSection {
            titleText: qsTr("Disabled fields controlled from tests")
            descriptionText: qsTr("This field is disabled in UI, but tests can still set its value through the automation API.")

            TextField {
                objectName: "rpcControlledField"
                enabled: false
                opacity: 1.0
                text: ""
                placeholderText: qsTr("initial-disabled-value")
                color: text.length > 0 ? root.valueSetColor : root.valueUnsetColor
                Layout.preferredWidth: 420
                Layout.alignment: Qt.AlignHCenter
            }
        }
    }
}
