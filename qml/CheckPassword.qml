import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

//import "common"
import "qrc:///qml/common"
import "common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "checkPassword"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight

    property var  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1)
        commonModel.pageName = objectName
        enableQtVirtualKeyboard = false // we need to use custom input keyboard instead of qt virtual keyboard
        textField.focus = false

        numKeypad.itemAt(9).visible  = false
        numKeypad.itemAt(11).visible = false

        console.log("[onCompleted] page:", commonModel.pageName)
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage.objectName
        enableQtVirtualKeyboard = true  // restore flag to use qt virtual keyboard

        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    TitleFrame {
        id: titleFrame
        subject: qsTr("Password Check")
    }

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
        ListElement { numBtnText: " " }
        ListElement { numBtnText: "0" }
        ListElement { numBtnText: " " }
    }

    ListModel {
        id: opKeyBtnList
        ListElement { opBtnText: "Clear" }
        ListElement { opBtnText: "Backspace" }
        ListElement { opBtnText: "Cancel" }
        ListElement { opBtnText: "Enter" }
    }

    Rectangle {
        id: bodyFrame
        x: 10
        y: titleFrame.x + titleFrame.height + 20
        width: GConsts.screenWidth - 20
        height: GConsts.screenHeight - y - 10
        color: GConsts.bodyframeColor

        TextField {
            id: textField
            y: 25
            width: 400
            height: 55
            anchors.horizontalCenterOffset: 0
            anchors.horizontalCenter: parent.horizontalCenter
            font.pixelSize: 25

            echoMode: TextInput.Password
            placeholderText: "Password field"

            MouseArea {
                anchors.fill: parent
                onClicked: {
                    focus = false
                }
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
                    id: numKeypad
                    model: numKeyBtnList
                    Rectangle {
                        width: 65; height: 65
                        Button {
                            text: numBtnText
                            font.pixelSize: 20
                            anchors.fill: parent

                            onClicked: {
                                if ( (index == 9) || (index == 11) ) {
                                    console.log("btn pressed:", text)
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
                            font.pixelSize: 20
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
                                    stack.StackView.view.pop()
                                    break;
                                case 3: // enter button
                                    if (prevPage.objectName === "mainScreen")
                                    {
                                        if (textField.text === commonModel.pinCode)
                                        {
                                            if ((commonModel.userLock === false) ||
                                                (commonModel.engLock  === false)
                                               )
                                            {
                                                commonModel.userLock = true
                                                commonModel.engLock  = true
                                                prevPage.lockImageSource = qsTr("qrc:/img/lock_64x64.png")
                                                commonModel.logDBG("screen lock state: unlock ==> lock")
                                            }
                                            else
                                            {
                                                commonModel.userLock = false
                                                prevPage.lockImageSource = qsTr("qrc:/img/unlock_64x64.png")
                                                commonModel.logDBG("screen lock state: lock ==> unlock")
                                            }
                                        }
                                    }
                                    else if (prevPage.objectName === "mainMenu")
                                    {
                                        if (textField.text === qsTr("46734719"))
                                        {
                                            commonModel.engLock = false
                                        }
                                    }

                                    stack.StackView.view.pop()
                                    break;
                                } // end of switch
                            }
                        }
                    }
                }
            }
        } // end of rectangle
    }
}
