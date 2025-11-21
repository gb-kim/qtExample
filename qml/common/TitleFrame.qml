import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "GlobalConsts.js" as GConsts

Item {
    x: 0
    y: 0
    width: GConsts.screenWidth
    height: 50

    property bool showBackButton: true
    property bool showDateTime: false
    property var  subject: qsTr("")

    Connections{
        target: screenCaptureModel
        onSigEnter:
        {
            if (id === "qrc:qml/MainScreen.qml")
            {
                stack.StackView.view.pop()
                //stack.StackView.view.pop()
                //stack.StackView.view.pop()
            }
            else
            {
                stack.StackView.view.replace(id)
            }
        }
    }

    Rectangle {
        x: 10
        y: 10
        width: GConsts.screenWidth - 20
        height: 50
        color: GConsts.titleframeColor
        //z: 3

        Label {
            x: 0
            y: 0
            text: subject
            font.pixelSize: 30
            anchors.fill: parent
            anchors.leftMargin: 10
            anchors.rightMargin: 200
            verticalAlignment: Text.AlignVCenter
        }

        Label {
            text: mainScreenModel.dateTime
            x: 460
            width: 310
            height: parent.height
            font.pixelSize: 20
            verticalAlignment: Text.AlignBottom
            horizontalAlignment: Text.AlignRight
            visible: showDateTime
        }

        Button {
            anchors.fill: parent
            text: qsTr("Back")
            anchors.rightMargin: 0
            anchors.leftMargin: 650
            font.pixelSize: 25
            visible: showBackButton
            onClicked: stack.StackView.view.pop()
        }
    }
}
