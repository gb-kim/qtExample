import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

//import "../common"
import "qrc:///qml/common"
import "../common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "calibrationMenu"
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
        subject: qsTr("Calibration Menu")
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
                btnText: "User Linearity"
                btnLink: "qrc:/qml/calibration/UserLinearity.qml"
            }
            ListElement {
                btnText: "GFM Zero/Span Calibration"
                btnLink: "qrc:/qml/calibration/GfmZeroSpanCal.qml"
            }
//            ListElement {
//                btnText: "Gas Factor CO"
//                btnLink: "qrc:/qml/calibration/GasFactorCo.qml"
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

                    //onClicked: stack.StackView.view.push(btnLink)
                }
            }
        }
    } // end of rectangle (body frame)
}
