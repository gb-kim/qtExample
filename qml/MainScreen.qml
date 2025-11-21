import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

//import "common"
import "qrc:///qml/common"
import "common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "mainScreen"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight

    TitleFrame {
        id: titleFrame
        subject: modelName
        showBackButton: false
        showDateTime: true
    }

    Rectangle {
        id: bodyFrame
        x: 10
        y: titleFrame.x + titleFrame.height + 20
        width: GConsts.screenWidth - 20
        height: GConsts.screenHeight - y - 10
        color: GConsts.bodyframeColor

        Label {
            id: label
            x: 8
            y: 381
            width: 391
            height: 19
            font.pixelSize: 12
            text: qsTr("SCD-90 (C) 1989 DONGWOO OPTRON CO., Ltd.")
            font.bold: true
            color: "white"
        }
    }

    property int     modelNum: gasTypeMax
    property int     conFontSize: 40
    property int     unitFontSize: 30
    property int     supportedGasCnt: 0
    property int     y_pos: 0
    property bool    debugMod: false

    property var     measureButtonColor: GConsts.buttonDefaultColor
    property var     zeroCheckButtonColor: GConsts.buttonDefaultColor
    property var     spanCheckButtonColor: GConsts.buttonDefaultColor
    property var     malfButtonColor: GConsts.buttonDefaultColor
    property var     warningButtonColor: GConsts.buttonDefaultColor
    property var     lockImageSource: qsTr("qrc:/img/lock_64x64.png")
    property bool    showLockImage: true
    property int     gfmModeValue: 0
    property double  dcpPressureValue: 0.0

    property bool    showTestButton: true

    Component.onCompleted: {
        for (var i = 0; i < modelNum; i++) {
            if (mainScreenModel.useFlag[i] === true) {
                conName.itemAt(i).mdata  = mainScreenModel.conName[i]
                conValue.itemAt(i).mdata = mainScreenModel.conValue[i].toFixed(2)
                conUnit.itemAt(i).mdata  = mainScreenModel.conUnit[i]

                conName.itemAt(i).visible = true
                conValue.itemAt(i).visible = true
                conUnit.itemAt(i).visible = true
            }
        }

        if ( commonModel.userLock === true) lockImageSource = qsTr("qrc:/img/lock_64x64.png")
        else                                lockImageSource = qsTr("qrc:/img/unlock_64x64.png")

        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
    }

    Timer {
        id: timer1
        running: true
        interval: 1000
        onTriggered: {
            timer1.restart()

            dcpPressureValue = mainScreenModel.getDcpPressure()

            supportedGasCnt = 0;

            for (var i = 0; i < modelNum; i++) {
                conName.itemAt(i).visible  = false
                conValue.itemAt(i).visible = false
                conUnit.itemAt(i).visible  = false

                if (mainScreenModel.useFlag[i] === true) {
                    conName.itemAt(i).mdata  = mainScreenModel.conName[i]
                    conValue.itemAt(i).mdata = mainScreenModel.conValue[i].toFixed(2)
                    conUnit.itemAt(i).mdata  = mainScreenModel.conUnit[i]

                    conName.itemAt(i).visible = true
                    conValue.itemAt(i).visible = true
                    conUnit.itemAt(i).visible = true

                    supportedGasCnt++;
                }
            }

            switch (supportedGasCnt) {
            case 0: y_pos =   0; break;
            case 1: y_pos = 140; break;
            case 2: y_pos = 100; break;
            case 3: y_pos =  50; break;
            case 4: y_pos =   0; break;
            }

            // check if lock state was changed by worker thread
            if ( commonModel.userLock === true)
            {
                lockImageSource = qsTr("qrc:/img/lock_64x64.png")
            }

            commonModel.kickOffWatchdogTick()  // reset watch dog tick
        }
    }

    Timer {
        // blink timer for lock image
        running: true
        interval: 500
        onTriggered: {
            restart()
            if (showLockImage) {
                showLockImage = false
                lockImage.source = qsTr("")
            }
            else {
                showLockImage = true
                lockImage.source = lockImageSource
            }
        }
    }

    Timer {
        running: true
        interval: 50
        onTriggered: {
            restart()

            gfmModeValue = mainScreenModel.getGfmMode()

            switch (gfmModeValue)
            {
            case 5:
                zeroCheckButtonColor = GConsts.buttonRunningColor
                spanCheckButtonColor = GConsts.buttonDefaultColor
                measureButtonColor   = GConsts.buttonDefaultColor
                break;
            case 6:
                zeroCheckButtonColor = GConsts.buttonDefaultColor
                spanCheckButtonColor = GConsts.buttonRunningColor
                measureButtonColor   = GConsts.buttonDefaultColor
                break;
            default:
                zeroCheckButtonColor = GConsts.buttonDefaultColor
                spanCheckButtonColor = GConsts.buttonDefaultColor
                measureButtonColor   = GConsts.buttonRunningColor
                break;
            }
        }
    }

    Column {
        x: bodyFrame.x
        y: bodyFrame.y + 20 + y_pos
        width : GConsts.screenWidth
        height: GConsts.screenHeight - y
        spacing: 20

        Repeater {
            id: conName
            model: modelNum
            Rectangle {
                x: 50
                width: 100
                height: 60
                color: debugMod ? "red": "transparent"

                property string mdata: qsTr("")
                Label {
                    text: mdata
                    font.pixelSize: conFontSize
                    anchors.fill: parent
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignRight
                }
            }
        }
    }

    Column {
        x: bodyFrame.x
        y: bodyFrame.y + 20 + y_pos
        width : GConsts.screenWidth
        height: GConsts.screenHeight - y
        spacing: 20

        Repeater {
            id: conValue
            model: modelNum
            Rectangle {
                x: 200
                width: 200
                height: 60
                color: debugMod ? "green": "transparent"

                property string mdata: qsTr("")
                Label {
                    text: mdata
                    font.pixelSize: conFontSize
                    anchors.fill: parent
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignRight
                    anchors.rightMargin: 30
                }
            }
        }
    }

    Column {
        x: bodyFrame.x
        y: bodyFrame.y + 20 + y_pos
        width: 780
        height: GConsts.screenHeight - y
        spacing: 20

        Repeater {
            id: conUnit
            model: modelNum
            Rectangle {
                x: 400
                width: 100
                height: 60
                color: debugMod ? "blue": "transparent"

                property string mdata: qsTr("")
                Label {
                    text: mdata
                    font.pixelSize: unitFontSize
                    anchors.fill: parent
                    verticalAlignment: Text.AlignBottom
                    horizontalAlignment: Text.AlignLeft
                    anchors.leftMargin: 10
                    anchors.bottomMargin: 10
                }
            }
        }
    }

    property int  item_y_pos: 0
    property int  item_height: 20
    property int  item_height_gap: 0
    property int  item_label_left_width: 80
    property int  item_label_right_width: 100

    GroupBox {
        id: gfmCondGroupBox
        x: 580
        y: 120
        width: 200
        height: 215
        opacity: 0.8
        spacing: -18
        //title: qsTr("GFM Cond")
        font.pixelSize: 15

        Label {
            id: lblGfmMode
            text: qsTr("GFM Mode")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
            font.pixelSize: 15
            x: 0
            y: item_y_pos + ((item_height + item_height_gap) * 0)
            width: item_label_left_width
            height: item_height
        }

        Label {
            id: lblVelGas
            text: qsTr("VelGas")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
            font.pixelSize: 15
            x: 0
            y: item_y_pos + ((item_height + item_height_gap) * 1)
            width: item_label_left_width
            height: item_height
        }

        Label {
            id: lblVelSound
            text: qsTr("VelSound")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
            font.pixelSize: 15
            x: 0
            y: item_y_pos + ((item_height + item_height_gap) * 2)
            width: item_label_left_width
            height: item_height
        }

        Label {
            id: lblCalTemp
            text: qsTr("CalTemp")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
            font.pixelSize: 15
            x: 0
            y: item_y_pos + ((item_height + item_height_gap) * 3)
            width: item_label_left_width
            height: item_height
        }

        Label {
            id: lblRsq0
            text: qsTr("Rsq0")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
            font.pixelSize: 15
            x: 0
            y: item_y_pos + ((item_height + item_height_gap) * 4)
            width: item_label_left_width
            height: item_height
        }

        Label {
            id: lblRsq1
            text: qsTr("Rsq1")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
            font.pixelSize: 15
            x: 0
            y: item_y_pos + ((item_height + item_height_gap) * 5)
            width: item_label_left_width
            height: item_height
        }

        Label {
            id: lblAdcDelay
            text: qsTr("ADC Delay")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
            font.pixelSize: 15
            x: 0
            y: item_y_pos + ((item_height + item_height_gap) * 6)
            width: item_label_left_width
            height: item_height
        }

        Label {
            id: lblDevDelayTime0
            text: qsTr("DDT0")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
            font.pixelSize: 15
            x: 0
            y: item_y_pos + ((item_height + item_height_gap) * 7)
            width: item_label_left_width
            height: item_height
        }

        Label {
            id: lblDevDelayTime1
            text: qsTr("DDT1")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
            font.pixelSize: 15
            x: 0
            y: item_y_pos + ((item_height + item_height_gap) * 8)
            width: item_label_left_width
            height: item_height
        }

        Label {
            id: lblDeadZoneTime
            text: qsTr("DZT")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
            font.pixelSize: 15
            x: 0
            y: item_y_pos + ((item_height + item_height_gap) * 9)
            width: item_label_left_width
            height: item_height
        }

        /////////////
        Label {
            id: gfmMode
            text: gfmModeValue
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
            font.pixelSize: 15
            x: item_label_left_width + 10
            y: item_y_pos + ((item_height + item_height_gap) * 0)
            width: item_label_right_width
            height: item_height
        }

        Label {
            id: velGas
            text: mainScreenModel.velocityGas.toFixed(2)
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
            font.pixelSize: 15
            x: item_label_left_width + 10
            y: item_y_pos + ((item_height + item_height_gap) * 1)
            width: item_label_right_width
            height: item_height
        }

        Label {
            id: velSound
            text: mainScreenModel.velocitySound.toFixed(2)
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
            font.pixelSize: 15
            x: item_label_left_width + 10
            y: item_y_pos + ((item_height + item_height_gap) * 2)
            width: item_label_right_width
            height: item_height
        }

        Label {
            id: calTemp
            text: mainScreenModel.calculatedTemp.toFixed(2)
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
            font.pixelSize: 15
            x: item_label_left_width + 10
            y: item_y_pos + ((item_height + item_height_gap) * 3)
            width: item_label_right_width
            height: item_height
        }

        Label {
            id: rsq_0
            text: mainScreenModel.rsq0.toFixed(4)
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
            font.pixelSize: 15
            x: item_label_left_width + 10
            y: item_y_pos + ((item_height + item_height_gap) * 4)
            width: item_label_right_width
            height: item_height
        }

        Label {
            id: rsq_1
            text: mainScreenModel.rsq1.toFixed(4)
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
            font.pixelSize: 15
            x: item_label_left_width + 10
            y: item_y_pos + ((item_height + item_height_gap) * 5)
            width: item_label_right_width
            height: item_height
        }

        Label {
            id: adcDelay
            text: mainScreenModel.adcDelay.toFixed(2)
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
            font.pixelSize: 15
            x: item_label_left_width + 10
            y: item_y_pos + ((item_height + item_height_gap) * 6)
            width: item_label_right_width
            height: item_height
        }

        Label {
            id: devDelayTime0
            text: mainScreenModel.devDelayTime0.toFixed(2)
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
            font.pixelSize: 15
            x: item_label_left_width + 10
            y: item_y_pos + ((item_height + item_height_gap) * 7)
            width: item_label_right_width
            height: item_height
        }

        Label {
            id: devDelayTime1
            text: mainScreenModel.devDelayTime1.toFixed(2)
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
            font.pixelSize: 15
            x: item_label_left_width + 10
            y: item_y_pos + ((item_height + item_height_gap) * 8)
            width: item_label_right_width
            height: item_height
        }

        Label {
            id: deadZoneTime
            text: mainScreenModel.deadZoneTime.toFixed(2)
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
            font.pixelSize: 15
            x: item_label_left_width + 10
            y: item_y_pos + ((item_height + item_height_gap) * 9)
            width: item_label_right_width
            height: item_height
        }
    } // end of groupbox

    GroupBox {
        id: miscInfoGroupBox
        x: 580
        y: 340
        width: 200
        height: 80
        opacity: 0.8
        spacing: -18
        //title: qsTr("Misc Info")
        font.pixelSize: 15

        Label {
            id: lblProbeTemp
            text: qsTr("Probe Temp")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
            font.pixelSize: 15
            x: 0
            y: 0
            width: 80
            height: 20
        }

        Label {
            id: lblSbTemp
            text: qsTr("SB Temp")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
            font.pixelSize: 15
            x: 0
            y: lblProbeTemp.y + lblProbeTemp.height
            width: 80
            height: 20
        }

        Label {
            id: lblDcpPressure
            text: qsTr("DCP Press")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
            font.pixelSize: 15
            x: 0
            y: lblSbTemp.y + lblSbTemp.height
            width: 80
            height: 20
        }

        /////////////
        Label {
            id: probeTemp
            text: qsTr("0.0")
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
            font.pixelSize: 15
            x: lblProbeTemp.x + lblProbeTemp.width + 10
            y: 0
            width: 100
            height: 20
        }

        Label {
            id: sbTemp
            text: mainScreenModel.sbTemp.toFixed(2)
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
            font.pixelSize: 15
            x: lblProbeTemp.x + lblProbeTemp.width + 10
            y: probeTemp.y + probeTemp.height
            width: 100
            height: 20
        }

        Label {
            id: dcpPressure
            text: dcpPressureValue.toFixed(2)
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
            font.pixelSize: 15
            x: lblDcpPressure.x + lblDcpPressure.width + 10
            y: sbTemp.y + sbTemp.height
            width: 100
            height: 20
        }
    } // end of groupbox

    Button {
        id: btnLock
        x: 500
        y: 400
        width: 64
        height: 64
        font.pixelSize: 12
        Image {
            id: lockImage
            source: lockImageSource
            anchors.fill: parent
        }

        background: Rectangle {
            color: "transparent"
        }

        onClicked: {
            stack.StackView.view.push("qrc:/qml/CheckPassword.qml")
        }
    }

    Button {
        id: btnMainMenu
        x: 580
        y: 424
        width: 200
        height: 40
        text: qsTr("MAIN MENU")
        font.pixelSize: 20

        background: Rectangle { color: parent.down? GConsts.buttonPressedColor : GConsts.buttonDefaultColor }
        onClicked: {
            if (commonModel.userLock === false) {
                stack.StackView.view.push("qrc:/qml/MainMenu.qml")
            }
        }
    }

    Button {
        id: btnMeasure
        x: 15
        y: 75
        width: 150
        height: 40
        text: qsTr("Measure")
        font.pixelSize: 20

        background: Rectangle { color: parent.down? GConsts.buttonPressedColor : measureButtonColor }
        onClicked: {
            mainScreenModel.setGfmMode(4);
        }
    }

    Button {
        id: btnZeroCheck
        x: btnMeasure.x + btnMeasure.width + 5
        y: 75
        width: 150
        height: 40
        text: qsTr("Zero Check")
        font.pixelSize: 20

        background: Rectangle { color: parent.down? GConsts.buttonPressedColor : zeroCheckButtonColor }
        onClicked: {
            if (commonModel.userLock === false)
            {
                mainScreenModel.setGfmMode(5);
            }
        }
    }

    Button {
        id: btnSpanCheck
        x: btnZeroCheck.x + btnZeroCheck.width + 5
        y: 75
        width: 150
        height: 40
        text: qsTr("Span Check")
        font.pixelSize: 20

        background: Rectangle { color: parent.down? GConsts.buttonPressedColor : spanCheckButtonColor }
        onClicked: {
            if (commonModel.userLock === false)
            {
                mainScreenModel.setGfmMode(6);
            }
        }
    }

    Button {
        id: btnMalFunction
        x: btnSpanCheck.x + btnSpanCheck.width + 5
        y: 75
        width: 150
        height: 40
        text: qsTr("MALFUNCTION")
        font.pixelSize: 20

        background: Rectangle { color: parent.down? GConsts.buttonPressedColor : malfButtonColor }
        onClicked: {
            stack.StackView.view.push("qrc:/qml/alarm/MalfAlarm.qml")
        }
    }
    Button {
        id: btnWarning
        x: btnMalFunction.x + btnMalFunction.width + 5
        y: 75
        width: 150
        height: 40
        text: qsTr("WARNING")
        font.pixelSize: 20

        background: Rectangle { color: parent.down? GConsts.buttonPressedColor : warningButtonColor }
        onClicked: {
            stack.StackView.view.push("qrc:/qml/alarm/WarningAlarm.qml")
        }
    }


    //////////////////////////////////////////////////////
    // Test Button
    //////////////////////////////////////////////////////
    Button {
        x: 35
        y: 374
        width: 130
        height: 25
        text: qsTr("Mode 2")
        font.pixelSize: 15
        visible: showTestButton

        onClicked: {
            mainScreenModel.setGfmMode(2);
        }
    }
    Button {
        x: 171
        y: 374
        width: 130
        height: 25
        text: qsTr("Mode 3")
        font.pixelSize: 15
        visible: showTestButton

        onClicked: {
            mainScreenModel.setGfmMode(3);
        }
    }
    Button {
        x: 35
        y: 413
        width: 130
        height: 25
        text: qsTr("Main Chart")
        font.pixelSize: 15
        visible: showTestButton

        onClicked: {
            stack.StackView.view.push("qrc:/qml/MainChart.qml")
        }
    }
    Button {
        x: 171
        y: 413
        width: 130
        height: 25
        text: qsTr("Raw Data Chart")
        font.pixelSize: 15
        visible: showTestButton

        onClicked: {
            stack.StackView.view.push("qrc:/qml/diag/RawDataChart.qml")
        }
    }
}
