import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

//import "../common"
import "qrc:///qml/common"
import "../common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "DiagMenu"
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
        subject: qsTr("Diagnostic Menu")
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
                btnText: "Digital Input Status"
                btnLink: "qrc:/qml/diag/DigitalInput.qml"
            }
            ListElement {
                btnText: "Digital Output Status"
                btnLink: "qrc:/qml/diag/DigitalOutput.qml"
            }
            ListElement {
                btnText: "Analog Input Status"
                btnLink: "qrc:/qml/diag/AnalogInput.qml"
            }
            ListElement {
                btnText: "Analog Output Status"
                btnLink: "qrc:/qml/diag/AnalogOutput.qml"
            }
            ListElement {
                btnText: "Digital Out Config Level"
                btnLink: "qrc:/qml/diag/DigitalOutLevelConfig.qml"
            }
            ListElement {
                btnText: "Main Chart"
                btnLink: "qrc:/qml/MainChart.qml"
            }
            ListElement {
                btnText: "Raw Data Chart"
                btnLink: "qrc:/qml/diag/RawDataChart.qml"
            }
            ListElement {
                btnText: "Debugging Config"
                btnLink: "qrc:/qml/diag/DebugConfig.qml"
            }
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

                    //onClicked: stack.StackView.view.push(btnLink)
                }
            }
        }
    } // end of rectangle (body frame)
}
