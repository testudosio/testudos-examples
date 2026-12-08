import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Testudos.TestApp.Components 1.0

ScrollView {
    id: root
    objectName: "pageSignals"

    clip: true

    property int signalClickCount: 0
    property color valueSetColor: "#0d47a1"
    property color valueUnsetColor: "#7b8ba3"

    ColumnLayout {
        width: root.availableWidth
        spacing: 12

        TestSection {
            titleText: qsTr("Testing signal clicked subscription")
            descriptionText: qsTr("The test sets subscription id in the disabled field and emits clicked() from the test API. The UI button stays disabled intentionally.")

            TextField {
                objectName: "signalSubscriptionIdField"
                enabled: false
                opacity: 1.0
                color: text.length > 0 ? root.valueSetColor : root.valueUnsetColor
                placeholderText: qsTr("Subscription id from test")
                Layout.preferredWidth: 420
                Layout.alignment: Qt.AlignHCenter
            }

            Button {
                objectName: "signalTestButton"
                text: qsTr("Disabled signal source button")
                Layout.preferredWidth: 220
                enabled: false

                onClicked: {
                    root.signalClickCount += 1
                }
            }

            Label {
                objectName: "signalTestButtonClickCountLabel"
                text: qsTr("Clicked count: ") + root.signalClickCount
            }

            Label {
                objectName: "signalEmissionCountLabel"
                text: qsTr("Signal emissions: ") + root.signalClickCount
            }
        }
    }
}
