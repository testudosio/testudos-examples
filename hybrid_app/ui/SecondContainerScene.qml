import QtQuick

Rectangle {
    id: cv2Root
    objectName: "cv2Root"
    color: "#bfd0ee"
    width: 400
    height: 300

    Text {
        id: cv2Label
        objectName: "cv2Label"
        anchors.centerIn: parent
        text: "Second container scene"
    }
}
