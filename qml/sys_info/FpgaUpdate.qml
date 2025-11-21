import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0
import Qt.labs.folderlistmodel 2.1

//import "../common"
import "qrc:///qml/common"
import "../common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "fpgaUpdate"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight

    property int     maxListCnt: 4
    property var     fpgaNameList
    property var     fpgaPathList
    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName

        enableQtVirtualKeyboard = false // we need to use custom input keyboard instead of qt virtual keyboard

        if (commonModel.scanUSB()) {
            showFirmwareList()
        }
        else {
            for (var i = 0; i < maxListCnt; i++) {
                repeater_app_button.itemAt(i).visible = false
                repeater_app_name.itemAt(i).visible = false
            }
        }
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        enableQtVirtualKeyboard = true  // restore flag to use qt virtual keyboard
    }

    TitleFrame {
        id: titleFrame
        subject: qsTr("FPGA Frimware Update")
    }

    Rectangle{
        id : progressPopup
        x:0
        y:0
        width: 800
        height: 480
        color: "#66000000"
        z:3
        Rectangle{
            x: 200
            y: 200
            width: 800 / 2
            height: 120
            color: "#3f3f3f"
            radius: 5
            border.width: 2
            border.color: "#ffffff"
            Text {
                id: progressTxt
                anchors.fill: parent
                color: "#ffffff"
                text: progressStatus()
                font.pointSize: 20
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }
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
                    showFirmwareList()
                }
                else {
                    for (var i = 0; i < maxListCnt; i++) {
                        repeater_app_button.itemAt(i).visible = false
                        repeater_app_name.itemAt(i).visible = false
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

                for (var i = 0; i < maxListCnt; i++) {
                    repeater_app_button.itemAt(i).visible = false
                    repeater_app_name.itemAt(i).visible = false
                }
            }
        }

        /////////////////////////////////////////////////
        Column {
            x: 100
            y: 120
            spacing: 20
            Repeater {
                id: repeater_app_name
                model: maxListCnt
                TextField {
                    width: 250
                    height: 40
                    font.pixelSize: 16
                    background: Rectangle { color: GConsts.colorDarkGray }
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    focus: false
                    visible: false
                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            focus = false
                        }
                    }
                }
            }
        }

        Column {
            x: 430
            y: 120
            spacing: 20
            Repeater {
                id: repeater_app_button
                model: maxListCnt
                Button {
                    width: 250
                    height: 40
                    text: "Update FPGA"
                    visible: false
                    background: Rectangle { color: parent.down? GConsts.buttonPressedColor : GConsts.buttonDefaultColor }
                    onClicked: {
                        fpgaPathList = fpgaUpdateModel.getFpgaPathList()
                        progressPopup.visible = true
                        fpgaUpdateModel.updateFirmware(fpgaPathList[index])
                    }
                }
            }
        }
    } // end of rectangle (body frame)

    function progressStatus() {
        var total = fpgaUpdateModel.fileSize
        var writeIndex = fpgaUpdateModel.writeFileSize

        var percent = (writeIndex / total) * 100

        return percent.toFixed(2) + "% ( " + writeIndex + " / " + total +" )"
    }

    function showFirmwareList() {
        fpgaNameList = fpgaUpdateModel.getFpgaNameList()

        for (var i = 0; i < fpgaNameList.length; i++) {
            if (i >= maxListCnt)
                break;

            repeater_app_button.itemAt(i).visible = true
            repeater_app_name.itemAt(i).visible = true
            repeater_app_name.itemAt(i).text = fpgaNameList[i]
        }
    }
}
