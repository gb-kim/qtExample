import QtQuick 2.0
import QtQuick.Controls 2.0
import QtQuick.VirtualKeyboard 2.0
import QtQuick.VirtualKeyboard.Settings 2.0

import "../common"
import "../common/GlobalConsts.js" as GConsts

Popup {
    x:0
    y:60
    width: 800
    height: 420
    visible: true
    modal: true

    signal popupKeyboardClosed(int id, int sub_id)

    Component.onCompleted: {
        textField.focus = false
        prevText = textField.text
    }
    Component.onDestruction: {
        console.log("popup keyboard is destroyed")
    }

    background: Rectangle {
        color: "transparent"
        border.color: "transparent"
    }

    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutsideParent

    property alias context_txt: textField.text
    property alias context_echoMode: textField.echoMode

    property var     context_id
    property string  prevText
    property int     item_id
    property int     item_sub_id
    property int     max_text_count: 1000
    property int     input_mode: 0 // 0: all
                                   // 1: integer only
                                   // 2: positive integer only
                                   // 3: positive floating point only

    ListModel {
        id: numKeyBtnList
        ListElement { numBtnText: "1" }
        ListElement { numBtnText: "2" }
        ListElement { numBtnText: "3" }
        ListElement { numBtnText: "4" }
        ListElement { numBtnText: "5" }
        ListElement { numBtnText: "6" }
        ListElement { numBtnText: "7" }
        ListElement { numBtnText: "8" }
        ListElement { numBtnText: "9" }
        ListElement { numBtnText: "0" }
        ListElement { numBtnText: "+/-" }
        ListElement { numBtnText: "." }
    }

    ListModel {
        id: opKeyBtnList
        ListElement { opBtnText: "Clear" }
        ListElement { opBtnText: "Backspace" }
        ListElement { opBtnText: "Cancel" }
        ListElement { opBtnText: "Enter" }
    }

    Rectangle {
        anchors.fill: parent
        color: "black"

        width : parent.width
        height: parent.height

        TextField {
            id: textField
            //x: 251
            y: 25
            width: 400
            height: 55
            anchors.horizontalCenterOffset: 0
            anchors.horizontalCenter: parent.horizontalCenter
            font.pixelSize: 25

            MouseArea {
                anchors.fill: parent
                onClicked: {
                    focus = false
                }
            }

            onAccepted: {
                close()
            }
        }

        Rectangle {
            id: numKeypadFrame
            x: 200
            y: 90
            width: 215
            height: 290
            color: "transparent"

            Grid {
                x: 0; y: 0
                rows: 4; columns: 3; spacing: 10
                anchors.fill: parent
                Repeater {
                    model: numKeyBtnList
                    Rectangle {
                        width: 65; height: 65
                        Button {
                            text: numBtnText
                            font.pixelSize: 25
                            anchors.fill: parent

                            onClicked: {
                                if (textField.length < max_text_count) {
                                    if (index == 10) {  // +/- button
                                        if (input_mode === 0 || input_mode === 1) {
                                            if (textField.text[0] === '-') {
                                                textField.text = textField.text.substring(1, textField.length)
                                            }
                                            else {
                                                textField.text = "-" + textField.text
                                            }
                                        }
                                    }
                                    else if (index == 11) {  // dot button
                                        if (input_mode === 0 || input_mode === 3) {
                                            if (findDotCharacter(textField.text) === false) {
                                                textField.text = textField.text + text
                                            }
                                        }
                                    }
                                    else // num button (0~9)
                                    {
                                        textField.text = textField.text + text
                                        //console.log("btn pressed", text)
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } // end of rectangle

        Rectangle {
            id: opKeypadFrame  // operation keypad frame
            x: 440
            y: 90
            width: 160
            height: 290
            color: "transparent"

            Column {
                x: 0
                y: 0
                spacing: 10
                anchors.fill: parent
                Repeater {
                    model: opKeyBtnList
                    Rectangle {
                        width: 140; height: 65
                        Button {
                            text: opBtnText
                            font.pixelSize: 25
                            anchors.fill: parent

                            onClicked: {
                                switch (index) {
                                case 0: // clear button
                                    textField.text = ""
                                    break;
                                case 1: // backspace button
                                    textField.text = textField.text.substring(0, textField.length - 1)
                                    break;
                                case 2: // cancel button
                                    textField.text = prevText
                                    close()
                                    break;
                                case 3: // enter button
                                    if (textField.text != "")
                                    {
                                        prevText = textField.text
                                        context_id.text = textField.text
                                        close()
                                        popupKeyboardClosed(item_id, item_sub_id)
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        } // end of rectangle
    }

    function findDotCharacter(str) {
        for (var i = 0; i < str.length; i++) {
            if (str[i] === '.') {
                //console.log("dot found")
                return true
            }
        }
        return false
    }

    function findMinusCharacter(str) {
        if (str[0] === '-') {
            return true
        }
        return false
    }
}
