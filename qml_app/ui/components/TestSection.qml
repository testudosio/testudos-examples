import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Testudos.TestApp.Helpers 1.0

Frame {
    id: root

    required property string titleText
    required property string descriptionText

    default property alias sectionContent: bodyColumn.data

    Layout.fillWidth: true

    background: Rectangle {
        color: AppTheme.sectionBackground
        border.color: AppTheme.sectionBorder
        border.width: 1
        radius: 8
    }

    contentItem: ColumnLayout {
        spacing: AppTheme.spacingSm

        Label {
            text: root.titleText
            color: AppTheme.sectionTitle
            font.bold: true
            Layout.fillWidth: true
        }

        Label {
            text: root.descriptionText
            color: AppTheme.sectionDescription
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }

        ColumnLayout {
            id: bodyColumn
            spacing: AppTheme.spacingSm
            Layout.fillWidth: true
        }
    }
}
