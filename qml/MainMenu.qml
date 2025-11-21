import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

//import "common"
import "qrc:///qml/common"
import "common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "mainMenu"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight

    property bool    showHiddenMenu
    property int     hiddenMenuIdx: 4
    property string  keyString
    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)

        repeater_menu_button.itemAt(hiddenMenuIdx).text = qsTr("")
        repeater_menu_button.itemAt(hiddenMenuIdx).background.color = "transparent"

        keyString = qsTr("")
        showHiddenMenu = false
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    TitleFrame {
        id: titleFrame
        subject: qsTr("Main Menu")
    }

    Rectangle {
        id: bodyFrame
        x: 10
        y: titleFrame.x + titleFrame.height + 20
        width: GConsts.screenWidth - 20
        height: GConsts.screenHeight - y - 10
        color: GConsts.bodyframeColor

        ListModel {
            id: menuList
            ListElement {
                btnText: "Setting"
                btnLink: "qrc:/qml/setting/SettingMenu.qml"
            }
            ListElement {
                btnText: "Calibration"
                btnLink: "qrc:/qml/calibration/CalibrationMenu.qml"
            }
            ListElement {
                btnText: "Diagnostic"
                btnLink: "qrc:/qml/diag/DiagMenu.qml"
            }
            ListElement {
                btnText: "System Info"
                btnLink: "qrc:/qml/sys_info/SystemInfoMenu.qml"
            }
            ListElement {
                btnText: "Factory Setting"
                btnLink: "qrc:/qml/factory/FactorySettingMenu.qml"
            }
        }

        Column {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter
            spacing: 15

            Repeater {
                id: repeater_menu_button
                model: menuList

                Button {
                    text: btnText
                    width: GConsts.menu1BtnWidth
                    height: GConsts.menu1BtnHeight
                    font.pixelSize: 25

                    onClicked: {
                        if ( (index === hiddenMenuIdx) && (commonModel.engLock === true)) {
                            if (showHiddenMenu) {
                                stack.StackView.view.push("qrc:/qml/CheckPassword.qml")
                            }
                        }
                        else {
                            if (showHiddenMenu) {
                                stack.StackView.view.push(btnLink)
                            }
                            else if (index < hiddenMenuIdx) {
                                stack.StackView.view.push(btnLink)
                            }
                        }
                    }
                }
            }
        }

        Button {
            id: btnA
            x: 0
            y: 0
            width: 128
            height: 100
            background: Rectangle {
                color: "transparent"
            }
            onClicked: {
                keyString += qsTr("A")
                if (keyString.length > 10)
                    keyString = qsTr("")
                console.log(keyString)
            }
        }

        Button {
            id: btnB
            x: 0
            y: 150
            width: 128
            height: 100
            background: Rectangle {
                color: "transparent"
            }
            onClicked: {
                keyString += qsTr("B")
                if (keyString.length > 10)
                    keyString = qsTr("")
            }
        }

        Button {
            id: btnC
            x: 0
            y: 300
            width: 128
            height: 100
            background: Rectangle {
                color: "transparent"
            }
            onClicked: {
                keyString += qsTr("C")
                if (keyString.length > 10)
                    keyString = qsTr("")
            }
        }

        Button {
            id: btnD
            x: 652
            y: 0
            width: 128
            height: 100
            background: Rectangle {
                color: "transparent"
            }
            onClicked: {
                keyString += qsTr("D")
                if (keyString.length > 10)
                    keyString = qsTr("")
            }
        }

        Button {
            id: btnE
            x: 652
            y: 143
            width: 128
            height: 100
            background: Rectangle {
                color: "transparent"
            }
            onClicked: {
                keyString += qsTr("E")
                if (keyString.length > 10)
                    keyString = qsTr("")
            }
        }

        Button {
            id: btnF
            x: 652
            y: 300
            width: 128
            height: 100
            background: Rectangle {
                color: "transparent"
            }
            onClicked: {
                keyString += qsTr("F")
                if (keyString.length > 10)
                    keyString = qsTr("")

                if (keyString === qsTr("ABCDEF"))
                {
                    showHiddenMenu = true
                    repeater_menu_button.itemAt(hiddenMenuIdx).text = menuList.get(hiddenMenuIdx).btnText
                    repeater_menu_button.itemAt(hiddenMenuIdx).background.color = "#e1e1e2"
                    timer.start()
                }
            }
        }
    } // end of rectangle (body frame)

    Timer {
        id: timer
        running: false
        interval: 500
        onTriggered: {
            restart()
            if (showHiddenMenu == false)
            {
                repeater_menu_button.itemAt(hiddenMenuIdx).text = qsTr("")
                repeater_menu_button.itemAt(hiddenMenuIdx).background.color = "transparent"
                keyString = qsTr("")
                stop()
            }
        }
    }
}
