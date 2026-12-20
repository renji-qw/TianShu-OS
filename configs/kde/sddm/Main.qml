import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQuick.Window 2.15

// 天枢恒 OS — 毛玻璃登录界面（三阶紫罗兰 + #5A2E7A 强调；动效统一 ease-out cubic、无回弹）
Rectangle {
    id: root
    width: Screen.width
    height: Screen.height

    property real bgOpacity: 0.0
    property real cardOffset: 10.0
    property real avatarOffset: 8.0
    property real clockOpacity: 0.0
    property real avatarOpacity: 0.0
    property real logoOpacity: 0.0
    property real cardOpacity: 0.0
    property date now: new Date()

    Timer {
        interval: 30000
        running: true
        repeat: true
        onTriggered: root.now = new Date()
    }

    function doLogin() {
        if (userField.text.length > 0 && passField.text.length > 0) {
            sddm.login(userField.text, passField.text, sessionBox.currentText)
        }
    }

    // 预模糊的静态紫罗兰晨光（壁纸源图由构建期生成，运行时不做模糊计算）
    Image {
        anchors.fill: parent
        source: config.background
        fillMode: Image.PreserveAspectCrop
        asynchronous: true
        opacity: root.bgOpacity
    }

    // 紫罗兰薄雾：轻微提亮，保证卡片与文字对比
    Rectangle {
        anchors.fill: parent
        color: Qt.rgba(0.886, 0.816, 0.910, 0.16)
        opacity: root.bgOpacity
    }

    Column {
        anchors.centerIn: parent
        spacing: 14

        // 时钟（轻柔淡入，不做跳动/回弹）
        Column {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 2
            opacity: root.clockOpacity
            Label {
                anchors.horizontalCenter: parent.horizontalCenter
                text: Qt.formatDateTime(root.now, "HH:mm")
                color: "#2C2C2C"
                font.pixelSize: 30
                font.weight: Font.DemiBold
            }
            Label {
                anchors.horizontalCenter: parent.horizontalCenter
                text: Qt.formatDateTime(root.now, "yyyy-MM-dd dddd")
                color: "#5A2E7A"
                font.pixelSize: 12
            }
        }

        // 12px 圆角头像框 + 天枢恒简化标
        Rectangle {
            id: avatar
            anchors.horizontalCenter: parent.horizontalCenter
            width: 58
            height: 58
            radius: 12
            color: "#F5EFE6"
            border.width: 1
            border.color: "#CEC5DB"
            opacity: root.avatarOpacity
            transform: Translate { y: root.avatarOffset }

            Image {
                anchors.centerIn: parent
                width: 40
                height: 40
                source: "assets/avatar-mark-128.png"
                fillMode: Image.PreserveAspectFit
                smooth: true
            }
        }

        // 居中悬浮的毛玻璃卡片（奶油白半透明，圆角克制）
        Rectangle {
            id: card
            anchors.horizontalCenter: parent.horizontalCenter
            width: 380
            height: 356
            radius: 18
            color: Qt.rgba(0.961, 0.937, 0.902, 0.74)
            border.width: 1
            border.color: Qt.rgba(1.0, 1.0, 1.0, 0.72)
            opacity: root.cardOpacity
            transform: Translate { y: root.cardOffset }

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 28
                spacing: 12

                Image {
                    Layout.alignment: Qt.AlignHCenter
                    Layout.preferredWidth: 196
                    Layout.preferredHeight: 59
                    source: "assets/logo-dark-512.png"
                    fillMode: Image.PreserveAspectFit
                    smooth: true
                    opacity: root.logoOpacity
                }

                Label {
                    Layout.alignment: Qt.AlignHCenter
                    text: qsTr("Serene · Resilient · Essential")
                    font.pixelSize: 11
                    color: "#5A2E7A"
                    opacity: root.logoOpacity
                    Layout.bottomMargin: 4
                }

                TextField {
                    id: userField
                    Layout.fillWidth: true
                    Layout.preferredHeight: 42
                    placeholderText: qsTr("用户名")
                    placeholderTextColor: "#6A5A7A"
                    color: "#2C2C2C"
                    font.pixelSize: 15
                    selectByMouse: true
                    text: typeof userModel !== "undefined" ? userModel.lastUser : ""
                    leftPadding: 12
                    rightPadding: 12
                    scale: activeFocus ? 1.006 : 1.0
                    Behavior on scale { NumberAnimation { duration: 200; easing.type: Easing.OutCubic } }
                    background: Rectangle {
                        radius: 10
                        color: "#E2D0E8"
                        border.width: userField.activeFocus ? 2 : 1
                        border.color: userField.activeFocus ? "#5A2E7A" : "#CEC5DB"
                        Behavior on border.color { ColorAnimation { duration: 200; easing.type: Easing.OutCubic } }
                        Behavior on border.width { NumberAnimation { duration: 200; easing.type: Easing.OutCubic } }
                    }
                    onAccepted: passField.forceActiveFocus()
                }

                TextField {
                    id: passField
                    Layout.fillWidth: true
                    Layout.preferredHeight: 42
                    placeholderText: qsTr("密码")
                    placeholderTextColor: "#6A5A7A"
                    color: "#2C2C2C"
                    echoMode: TextInput.Password
                    font.pixelSize: 15
                    selectByMouse: true
                    leftPadding: 12
                    rightPadding: 12
                    scale: activeFocus ? 1.006 : 1.0
                    Behavior on scale { NumberAnimation { duration: 200; easing.type: Easing.OutCubic } }
                    background: Rectangle {
                        radius: 10
                        color: "#E2D0E8"
                        border.width: passField.activeFocus ? 2 : 1
                        border.color: passField.activeFocus ? "#5A2E7A" : "#CEC5DB"
                        Behavior on border.color { ColorAnimation { duration: 200; easing.type: Easing.OutCubic } }
                        Behavior on border.width { NumberAnimation { duration: 200; easing.type: Easing.OutCubic } }
                    }
                    onAccepted: root.doLogin()
                }

                ComboBox {
                    id: sessionBox
                    Layout.fillWidth: true
                    Layout.preferredHeight: 38
                    model: typeof sessionModel !== "undefined" ? sessionModel : []
                    textRole: "name"
                    font.pixelSize: 13
                    background: Rectangle {
                        radius: 10
                        color: "#D8D1E6"
                        border.width: 1
                        border.color: sessionBox.activeFocus ? "#5A2E7A" : "#CEC5DB"
                        Behavior on border.color { ColorAnimation { duration: 160; easing.type: Easing.OutCubic } }
                    }
                    contentItem: Text {
                        leftPadding: 12
                        text: sessionBox.displayText
                        color: "#2C2C2C"
                        font: sessionBox.font
                        verticalAlignment: Text.AlignVCenter
                        elide: Text.ElideRight
                    }
                }

                Button {
                    id: loginButton
                    Layout.fillWidth: true
                    Layout.preferredHeight: 42
                    text: qsTr("进入天枢恒")
                    font.pixelSize: 15
                    scale: pressed ? 0.985 : 1.0
                    Behavior on scale { NumberAnimation { duration: 120; easing.type: Easing.OutCubic } }
                    contentItem: Text {
                        text: loginButton.text
                        color: "#F5EFE6"
                        font: loginButton.font
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                    background: Rectangle {
                        radius: 10
                        color: loginButton.down ? "#4A2566"
                                        : loginButton.hovered ? "#6B3A8E"
                                        : "#5A2E7A"
                        border.width: 1
                        border.color: Qt.rgba(1.0, 1.0, 1.0, 0.22)
                        Behavior on color { ColorAnimation { duration: 150; easing.type: Easing.OutCubic } }
                    }
                    onClicked: root.doLogin()
                }
            }
        }

        // 错误提示（淡入淡出，不抖动）
        Label {
            id: errorLabel
            anchors.horizontalCenter: parent.horizontalCenter
            text: ""
            color: "#8E2F4A"
            font.pixelSize: 13
            opacity: text.length > 0 ? 1.0 : 0.0
            Behavior on opacity { NumberAnimation { duration: 160; easing.type: Easing.OutCubic } }
        }
    }

    // 入场：背景慢速显影 → 卡片/头像/时钟柔化上浮，统一 OutCubic，无回弹
    ParallelAnimation {
        id: startupAnim
        NumberAnimation { target: root; property: "bgOpacity"; from: 0.0; to: 1.0; duration: 700; easing.type: Easing.OutCubic }
        NumberAnimation { target: root; property: "cardOpacity"; from: 0.0; to: 1.0; duration: 420; easing.type: Easing.OutCubic }
        NumberAnimation { target: root; property: "cardOffset"; from: 10.0; to: 0.0; duration: 420; easing.type: Easing.OutCubic }
        NumberAnimation { target: root; property: "avatarOpacity"; from: 0.0; to: 1.0; duration: 360; easing.type: Easing.OutCubic }
        NumberAnimation { target: root; property: "avatarOffset"; from: 8.0; to: 0.0; duration: 360; easing.type: Easing.OutCubic }
        NumberAnimation { target: root; property: "logoOpacity"; from: 0.0; to: 1.0; duration: 340; easing.type: Easing.OutCubic }
        NumberAnimation { target: root; property: "clockOpacity"; from: 0.0; to: 1.0; duration: 520; easing.type: Easing.OutCubic }
    }

    Connections {
        target: typeof sddm !== "undefined" ? sddm : null
        function onLoginFailed() {
            errorLabel.text = qsTr("认证失败，请重试")
            passField.text = ""
            passField.forceActiveFocus()
        }
        function onLoginSucceeded() {
            errorLabel.text = ""
        }
        function onInformationMessage(message) {
            errorLabel.text = message
        }
    }

    Component.onCompleted: {
        startupAnim.start()
        if (typeof userModel !== "undefined" && userModel.lastUser !== "") {
            passField.forceActiveFocus()
        } else {
            userField.forceActiveFocus()
        }
    }
}
