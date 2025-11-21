import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

//import "../common"
import "qrc:///qml/common"
import "../common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "systemInfoMenu"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight

    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
    }

    TitleFrame {
        id: titleFrame
        subject: qsTr("System Info Menu")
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
                btnText: "Log"
                btnLink: "qrc:/qml/sys_info/Version.qml"
            }
            ListElement {
                btnText: "Version"
                btnLink: "qrc:/qml/sys_info/Version.qml"
            }
            ListElement {
                btnText: "Config Backup"
                btnLink: "qrc:/qml/sys_info/Version.qml"
            }
            ListElement {
                btnText: "Program Update"
                btnLink: "qrc:/qml/sys_info/Version.qml"
            }
            ListElement {
                btnText: "FPGA Firmware Update"
                btnLink: "qrc:/qml/sys_info/FpgaUpdate.qml"
            }
            ListElement {
                btnText: "Screen Capture"
                btnLink: "qrc:/qml/sys_info/ScreenCapture.qml"
            }
        }

        Column {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter
            spacing: 15

            Repeater {
                model: menuList

                Button {
                    text: btnText
                    width: GConsts.menu1BtnWidth
                    height: GConsts.menu1BtnHeight
                    font.pixelSize: 25

                    onClicked: stack.StackView.view.push(btnLink)
                }
            }
        }
    } // end of rectangle (body frame)
}
