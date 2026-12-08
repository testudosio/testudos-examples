import QtQuick

Rectangle {
    id: lazyRoot
    objectName: "lazyRoot"
    color: "#bfd0ee"
    width: 400
    height: 300

    Text {
        id: lazyLabel
        objectName: "lazyLabel"
        anchors.centerIn: parent
        text: "Lazy scene"
    }
}
