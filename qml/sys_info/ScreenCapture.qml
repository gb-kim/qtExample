import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

//import "../common"
import "qrc:///qml/common"
import "../common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "screenCapture"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight

    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        enableQtVirtualKeyboard = false // we need to use custom input keyboard instead of qt virtual keyboard
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        enableQtVirtualKeyboard = true  // restore flag to use qt virtual keyboard
    }

    TitleFrame {
        id: titleFrame
        subject: qsTr("Screen Capture")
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

        Button {
            x: 50
            y: 30
            width: 300
            height: 40
            text: qsTr("Scan USB")
            font.pixelSize: 20
            background: Rectangle { color: parent.down? GConsts.buttonPressedColor : GConsts.buttonDefaultColor }

            onClicked: {
                if (commonModel.scanUSB()) {
                    isUsbAvailable = true
                    showCfgList()

                    if (cfgNameList.length < maxListCnt) {
                        btnBackupConfig.opacity = 1.0
                        btnBackupConfig.enabled = true
                    }
                    else {
                        btnBackupConfig.opacity = 0.3
                        btnBackupConfig.enabled = false
                    }
                }
                else {
                    isUsbAvailable = false
                    btnBackupConfig.opacity = 0.3
                    btnBackupConfig.enabled = false
                    for (var i = 0; i < maxListCnt; i++) {
                        btn_repeater_restore_button.itemAt(i).visible = false
                        btn_repeater_cfg_delete.itemAt(i).visible = false
                        repeater_cfg_name.itemAt(i).visible = false
                    }
                }
            }
        }

        Button {
            x: 430
            y: 30
            width: 300
            height: 40
            text: qsTr("Unmount USB")
            font.pixelSize: 20
            background: Rectangle { color: parent.down? GConsts.buttonPressedColor : GConsts.buttonDefaultColor }
            onClicked: {
                commonModel.unmountUSB()
                isUsbAvailable = false
                btnBackupConfig.opacity = 0.3
                btnBackupConfig.enabled = false

                for (var i = 0; i < maxListCnt; i++) {
                    btn_repeater_restore_button.itemAt(i).visible = false
                    btn_repeater_cfg_delete.itemAt(i).visible = false
                    repeater_cfg_name.itemAt(i).visible = false
                }
            }
        }

        /////////////////////////////////////////////////
        Button {
            x: 240
            y: 250
            width: 300
            height: 40
            text: qsTr("Start Screen Capture")
            font.pixelSize: 20
            background: Rectangle { color: parent.down? GConsts.buttonPressedColor : GConsts.buttonDefaultColor }
            onClicked: {
                screenCaptureModel.startAllScreenCapture()
            }
        }
    } // end of rectangle (body frame)
}
