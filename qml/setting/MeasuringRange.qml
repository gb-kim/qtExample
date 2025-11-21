import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

//import "../common"
import "qrc:///qml/common"
import "../common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "measuringRange"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight

    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        enableQtVirtualKeyboard = false // we need to use custom input keyboard instead of qt virtual keyboard

        measuringRangeModel.reloadConfig()
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        enableQtVirtualKeyboard = true  // restore flag to use qt virtual keyboard
    }

    TitleFrame {
        id: titleFrame
        subject: qsTr("Measuring Range")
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
            x: 200
            y: 25
            width: 160
            height: 40
            text: qsTr("MIN")
            font.pixelSize: 25
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }

        Label {
            x: 380
            y: 25
            width: 160
            height: 40
            text: qsTr("MAX")
            font.pixelSize: 25
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
        }

        /////////////////////////////////////////////////
        Rectangle{
            x: parent.x
            y: 70
            width: parent.width - x
            height: parent.height - y
            color: GConsts.bodyframeColor

            Column {
                spacing: 1
                Repeater {
                    model: gasTypeMax
                    Label {
                        x: 15
                        width: 160
                        height: 50
                        text: measuringRangeModel.gasName[index]
                        font.pixelSize: 25
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                    }
                }
            }

            Column {
                spacing: 1
                Repeater {
                    id: repeater_range_min
                    model: gasTypeMax
                    TextField {
                        id: range_min
                        x: 200
                        width: 160
                        height: 50
                        text: measuringRangeModel.rangeMin[index]
                        font.pixelSize: 25
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                popupKeyboard.visible = true
                                popupKeyboard.context_id = range_min
                                popupKeyboard.context_txt = qsTr("") //range_min.text
                            }
                        }
                    }
                }
            }

            Column {
                spacing: 1
                Repeater {
                    id: repeater_range_max
                    model: gasTypeMax
                    TextField {
                        id: range_max
                        x: 380
                        width: 160
                        height: 50
                        text: measuringRangeModel.rangeMax[index]
                        font.pixelSize: 25
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                popupKeyboard.visible = true
                                popupKeyboard.context_id = range_max
                                popupKeyboard.context_txt = qsTr("") //range_max.text
                            }
                        }
                    }
                }
            }

            Column {
                spacing: 1
                Repeater {
                    model: gasTypeMax
                    Label {
                        x: 560
                        width: 160
                        height: 50
                        text: measuringRangeModel.gasUnit[index]
                        font.pixelSize: 25
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignLeft
                    }
                }
            }
        } // end of rectangle (column item)

        Button {
            id: btnApply
            x: 310
            y: 340
            width: 160
            height: 40
            text: qsTr("Apply")
            font.pixelSize: 25
            background: Rectangle { color: parent.down? GConsts.buttonPressedColor : GConsts.buttonDefaultColor }

            onClicked: {
                for (var i = 0; i < gasTypeMax; i++) {
                    measuringRangeModel.rangeMin[i] = parseFloat(repeater_range_min.itemAt(i).text)
                    measuringRangeModel.rangeMax[i] = parseFloat(repeater_range_max.itemAt(i).text)
                }

                measuringRangeModel.updateConfig()
            }
        }
    } // end of rectangle (body frame)
}
