import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

//import "../common"
import "qrc:///qml/common"
import "../common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "responseTime"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight

    property bool    isComponentInitialized: false
    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        enableQtVirtualKeyboard = false // we need to use custom input keyboard instead of qt virtual keyboard

        tfResponseTime.text = responseTimeModel.getResponseTime()
        isComponentInitialized = true
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        enableQtVirtualKeyboard = true  // restore flag to use qt virtual keyboard
    }

    TitleFrame {
        id: titleFrame
        subject: qsTr("Response Time")
    }

    PopupKeyboard {
        id: popupKeyboard
        visible: false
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
            x: 50
            y: 70
            width: 230
            height: 40
            text: qsTr("Response Time")
            font.pixelSize: 25
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }

        TextField {
            id: tfResponseTime
            x: 300
            y: 70
            width: 150
            height: 40
            font.pixelSize: 20
            horizontalAlignment: Text.AlignRight
            MouseArea {
                anchors.fill: parent
                onClicked: {
                    popupKeyboard.visible = true
                    popupKeyboard.context_id = tfResponseTime
                    popupKeyboard.context_txt = qsTr("")
                    popupKeyboard.input_mode = 2  // positive integer only
                    popupKeyboard.max_text_count = 3;
                }
            }

            onTextChanged: {
                if (isComponentInitialized === false) return
                responseTimeModel.updateResponseTime(parseInt(tfResponseTime.text))
            }
        }
    } // end of rectangle (body frame)
}
