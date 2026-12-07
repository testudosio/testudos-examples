import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Testudos.TestApp.Components 1.0

ScrollView {
    id: root
    objectName: "pageCppProperties"

    required property QtObject cppExposedObject

    clip: true
    property string addResultText: ""
    property string concatResultText: ""
    property color valueSetColor: "#0d47a1"
    property color valueUnsetColor: "#7b8ba3"

    ColumnLayout {
        width: root.availableWidth
        spacing: 12

        TestSection {
            titleText: qsTr("C++ object properties and methods in one section")
            descriptionText: qsTr("This section documents calls executed from tests: cppExposedObject.property set, cppExposedObject.add(2, 3), cppExposedObject.concat(\"foo\", \"bar\"), and passing an object parameter.")

            Label {
                text: qsTr("Test action: cppExposedObject.customProperty = \"setting custom property from test\"")
                Layout.fillWidth: true
            }

            TextField {
                objectName: "cppExposedObjectCustomPropertyField"
                enabled: false
                opacity: 1.0
                text: root.cppExposedObject ? root.cppExposedObject.customProperty : ""
                color: text.length > 0 ? root.valueSetColor : root.valueUnsetColor
                placeholderText: qsTr("cppExposedObject.customProperty result here")
                Layout.preferredWidth: 420
            }

            Label {
                text: qsTr("Test action: cppExposedObject.add(2, 3)")
                Layout.fillWidth: true
            }

            TextField {
                objectName: "cppExposedObjectAddResultField"
                enabled: false
                opacity: 1.0
                text: root.addResultText
                color: text.length > 0 ? root.valueSetColor : root.valueUnsetColor
                placeholderText: qsTr("add() result appears here")
                Layout.preferredWidth: 420
            }

            Label {
                text: qsTr("Test action: cppExposedObject.concat(\"foo\", \"bar\")")
                Layout.fillWidth: true
            }

            TextField {
                objectName: "cppExposedObjectConcatResultField"
                enabled: false
                opacity: 1.0
                text: root.concatResultText
                color: text.length > 0 ? root.valueSetColor : root.valueUnsetColor
                placeholderText: qsTr("concat(foo, bar) result appears here")
                Layout.preferredWidth: 420
            }

            Label {
                text: qsTr("Test action: cppExposedObject.setTarget(<Object>)")
                Layout.fillWidth: true
            }

            Item {
                id: cppTargetParamObject
                objectName: "cppTargetParamObject"
                width: 0
                height: 0
                visible: false
            }

            TextField {
                objectName: "cppExposedObjectLastTargetNameLabel"
                text: qsTr("cppExposedObject.lastTargetName: ") + (root.cppExposedObject ? root.cppExposedObject.lastTargetName : "")
                enabled: false
                opacity: 1.0
                color: text.endsWith(" ") ? root.valueUnsetColor : root.valueSetColor
                Layout.preferredWidth: 420
            }

            TextField {
                objectName: "cppExposedObjectLastTargetAddressLabel"
                text: qsTr("cppExposedObject.lastTargetAddress: ") + (root.cppExposedObject ? root.cppExposedObject.lastTargetAddress : "")
                enabled: false
                opacity: 1.0
                color: text.endsWith(" ") ? root.valueUnsetColor : root.valueSetColor
                Layout.preferredWidth: 420
            }
        }
    }
}
