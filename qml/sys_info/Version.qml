import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

//import "../common"
import "qrc:///qml/common"
import "../common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "version"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight

    property string  keyString
    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName

        lblProgramVersionLabel.visible = false;
        lblProgramVersionValue.visible = false;
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
    }

    TitleFrame {
        id: titleFrame
        subject: qsTr("Version")
    }

    Rectangle {
        id: bodyFrame
        x: 10
        y: titleFrame.x + titleFrame.height + 20
        width: GConsts.screenWidth - 20
        height: GConsts.screenHeight - y - 10
        color: GConsts.bodyframeColor

        /////////////////////////////////////////////////
        Label {
            x: 150
            y: 50
            width: 200
            height: 30
            text: qsTr("SN")
            font.pixelSize: 20
        }

        Label {
            x: 370
            y: 50
            width: 270
            height: 30
            text: qsTr("0000")
            font.pixelSize: 20
        }

        /////////////////////////////////////////////////
        Label {
            x: 150
            y: 100
            width: 200
            height: 30
            text: qsTr("SW Revision")
            font.pixelSize: 20
        }

        Label {
            x: 370
            y: 100
            width: 270
            height: 30
            text: certifiedVersion
            font.pixelSize: 20
        }

        /////////////////////////////////////////////////
        Label {
            id: lblProgramVersionLabel
            x: 150
            y: 150
            width: 200
            height: 30
            text: qsTr("Program Version")
            font.pixelSize: 20
        }

        Label {
            id: lblProgramVersionValue
            x: 370
            y: 150
            width: 270
            height: 30
            text: programVersion
            font.pixelSize: 20
        }

        /////////////////////////////////////////////////
        Button {
            id: btnA
            x: 0
            y: 0
            width: 128
            height: 100
            background: Rectangle { color: "transparent" }
            onClicked: {
                keyString += qsTr("A")
                if (keyString.length > 50)
                    keyString = qsTr("")
            }
        }

        Button {
            id: btnB
            x: 0
            y: 150
            width: 128
            height: 100
            background: Rectangle { color: "transparent" }
            onClicked: {
                keyString += qsTr("B")
                if (keyString.length > 50)
                    keyString = qsTr("")
            }
        }

        Button {
            id: btnC
            x: 0
            y: 300
            width: 128
            height: 100
            background: Rectangle { color: "transparent" }
            onClicked: {
                keyString += qsTr("C")
                if (keyString.length > 50)
                    keyString = qsTr("")
            }
        }
        Button {
            id: btnD
            x: 652
            y: 0
            width: 128
            height: 100
            background: Rectangle { color: "transparent" }
            onClicked: {
                keyString += qsTr("D")
                if (keyString.length > 50)
                    keyString = qsTr("")
            }
        }

        Button {
            id: btnE
            x: 652
            y: 150
            width: 128
            height: 100
            background: Rectangle { color: "transparent" }
            onClicked: {
                keyString += qsTr("E")
                if (keyString.length > 50)
                    keyString = qsTr("")
            }
        }

        Button {
            id: btnF
            x: 652
            y: 300
            width: 128
            height: 100
            background: Rectangle { color: "transparent" }
            onClicked: {
                keyString += qsTr("F")
                if (keyString.length > 50)
                    keyString = qsTr("")

                if (commonModel.engLock == false) {
                    if (keyString === qsTr("AAABBBCCCDDDEEEFFF")) {
                        lblProgramVersionLabel.visible = true;
                        lblProgramVersionValue.visible = true;
                    }
                }
            }
        }
    } // end of rectangle (body frame)
}
