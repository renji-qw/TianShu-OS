import QtQuick 2.7

// 天枢恒 OS — installer welcome page（三阶紫罗兰静态底 + 天枢恒深紫 logo）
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

    Image {
        id: wordmark
        anchors.top: parent.top
        anchors.topMargin: 28
        anchors.horizontalCenter: parent.horizontalCenter
        source: "logo.png"
        width: 300
        height: 90
        fillMode: Image.PreserveAspectFit
        smooth: true
    }

    Column {
        anchors.centerIn: parent
        spacing: 16

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "TIANSHU HENG OS"
            color: "#5A2E7A"
            font.pixelSize: 36
            font.bold: true
        }

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Serene · Resilient · Essential"
            color: "#2C2C2C"
            font.pixelSize: 17
        }
    }
}
