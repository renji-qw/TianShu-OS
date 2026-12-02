import QtQuick 2.7

// TianShu OS — installer welcome page
// Top banner carries one official Debian spiral (original colors, no stretch).
// Small text is ASCII only. No drawn logo, no boxed panel.
Rectangle {
    anchors.fill: parent

    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#E2D0E8" }
            GradientStop { position: 0.55; color: "#D8D1E6" }
            GradientStop { position: 1.0; color: "#CEC5DB" }
        }
    }

    // top banner: one small Debian spiral, original proportions
    Image {
        id: spiral
        anchors.top: parent.top
        anchors.topMargin: 24
        anchors.horizontalCenter: parent.horizontalCenter
        source: "logo.png"
        width: 64
        height: 64
        fillMode: Image.PreserveAspectFit
        smooth: true
    }

    Column {
        anchors.centerIn: parent
        spacing: 18

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "TianShu OS"
            color: "#2A2438"
            font.pixelSize: 42
            font.bold: true
        }

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Installer"
            color: "#3A2C4A"
            font.pixelSize: 18
        }
    }
}
