import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

//import "../common"
import "qrc:///qml/common"
import "../common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "settingMenu"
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
        subject: qsTr("Setting Menu")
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
                btnText: "Measuring Range"
                btnLink: "qrc:/qml/setting/MeasuringRange.qml"
            }
            ListElement {
                btnText: "Warning Range"
                btnLink: "qrc:/qml/setting/ResponseTime.qml"
            }
            ListElement {
                btnText: "Response Time"
                btnLink: "qrc:/qml/setting/ResponseTime.qml"
            }
            ListElement {
                btnText: "Malfunction Config"
                btnLink: "qrc:/qml/setting/ResponseTime.qml"
            }
            ListElement {
                btnText: "DCP Probe"
                btnLink: "qrc:/qml/setting/ResponseTime.qml"
            }
            ListElement {
                btnText: "Digital Comm."
                btnLink: "qrc:/qml/setting/ResponseTime.qml"
            }
            ListElement {
                btnText: "System Time"
                btnLink: "qrc:/qml/setting/ResponseTime.qml"
            }
            ListElement {
                btnText: "Serial Port Mapping"
                btnLink: "qrc:/qml/setting/ResponseTime.qml"
            }
            ListElement {
                btnText: "Gas Flow Meter Config"
                btnLink: "qrc:/qml/setting/ResponseTime.qml"
            }
            ListElement {
                btnText: "Serial Number"
                btnLink: "qrc:/qml/setting/ResponseTime.qml"
            }
//            ListElement {
//                btnText: "..."
//                btnLink: "qrc:/qml/setting/SettingMenuNext1.qml"
//            }
        }

        Grid {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.verticalCenter

            columns: 2
            spacing: 25

            Repeater {
                model: menuList

                Button {
                    text: btnText
                    width: GConsts.menu2BtnWidth
                    height: GConsts.menu2BtnHeight
                    font.pixelSize: 25

                    onClicked: stack.StackView.view.push(btnLink)
                }
            }
        }
    } // end of rectangle (body frame)
}
