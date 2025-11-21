import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

//import "../common"
import "qrc:///qml/common"
import "../common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "warningAlarm"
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
        subject: qsTr("Warning Alarm")
    }

    Rectangle {
        id: bodyFrame
        x: 10
        y: titleFrame.x + titleFrame.height + 20
        width: GConsts.screenWidth - 20
        height: GConsts.screenHeight - y - 10
        color: GConsts.bodyframeColor

        Rectangle {
            x: parent.x
            y: 15
            width: 760
            height: 30
            color: "transparent"
            Label {
                x: 10
                width: 300
                height: 25
                text: "Warning Event"
                verticalAlignment: Text.AlignVCenter
                anchors.verticalCenter: parent.verticalCenter
                color: "white"
                font.pixelSize: 20
            }
            Label {
                x: 350
                width: 100
                height: 25
                text: "Rising Time"
                verticalAlignment: Text.AlignVCenter
                anchors.verticalCenter: parent.verticalCenter
                color: "white"
                font.pixelSize: 20
            }

            Label {
                x: 570
                width: 100
                height: 25
                text: "Falling Time"
                verticalAlignment: Text.AlignVCenter
                anchors.verticalCenter: parent.verticalCenter
                color: "white"
                font.pixelSize: 20
            }
        }

        Rectangle{
            x: parent.x
            y: 50
            width: parent.width - x
            height: parent.height - 50
            color: GConsts.bodyframeColor

            Flickable {
                width: parent.width
                height: parent.height
                contentHeight: 30 * warningAlarmModel.alarmCount + 300
                clip: true  // prevent drawing column outside the scrollview borders

                Column {
                    spacing: 1

                    Repeater {
                        id: alarmItem
                        model: warningAlarmModel.alarmCount

                        Rectangle {
                            width: 760
                            height: 30
                            color: "black"
                            border.color: "red"
                            Label {
                                x: 10
                                width: 300
                                height: 25
                                text: warningAlarmModel.alarmName[index]
                                verticalAlignment: Text.AlignVCenter
                                anchors.verticalCenter: parent.verticalCenter
                                color: "red"
                                font.pixelSize: 20
                            }

                            Label {
                                x: 350
                                width: 100
                                height: 25
                                text: warningAlarmModel.risingTime[index]
                                verticalAlignment: Text.AlignVCenter
                                anchors.verticalCenter: parent.verticalCenter
                                color: "blue"
                                font.pixelSize: 20
                            }

                            Label {
                                x: 570
                                width: 100
                                height: 25
                                text: warningAlarmModel.fallingTime[index]
                                verticalAlignment: Text.AlignVCenter
                                anchors.verticalCenter: parent.verticalCenter
                                color: "white"
                                font.pixelSize: 20
                            }
                        }
                    }
                }
            }
        }

        Button {
            id: btnClearAlarm
            x: 650
            y: 362
            width: 120
            height: 30
            text: qsTr("Clear")
            font.pixelSize: 20
            onClicked: warningAlarmModel.clearAlarm()
        }
    } // end of rectangle (body frame)
}
