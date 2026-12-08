import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Testudos.TestApp.Components 1.0

ScrollView {
    id: root
    objectName: "pageAutArgs"

    clip: true
    property color valueSetColor: "#0d47a1"
    property color valueUnsetColor: "#7b8ba3"

    ColumnLayout {
        width: root.availableWidth
        spacing: 12

        TestSection {
            titleText: qsTr("Testing AUT profile arguments")
            descriptionText: qsTr("Run different AUT profiles and validate arguments shown in this disabled input field.")

            TextField {
                objectName: "autArgsLabel"
                text: Qt.application.arguments.slice(1).join(" ")
                enabled: false
                opacity: 1.0
                color: text.length > 0 ? root.valueSetColor : root.valueUnsetColor
                Layout.preferredWidth: 520
            }
        }
    }
}
