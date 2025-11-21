import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0
import QtCharts 2.0

//import "common"
import "qrc:///qml/common"
import "common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "mainChart"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight

    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)

        for (var i = 0; i < mainChartModel.seriesCount; i++) {
            mainChartModel.setSeries(i, chartView.series(i))

            if (mainScreenModel.useFlag[i] === true) {
                chartView.series(i).name = mainScreenModel.conName[i]
                chartView.series(i).visible = true
            }
            else {
                chartView.series(i).name = qsTr("")
                chartView.series(i).visible = false
            }
        }

        //console.log("DateTimeMin: ", mainChartModel.dateTimeMin)
        //console.log("DateTimeMax: ", mainChartModel.dateTimeMax)
    }

    Component.onDestruction: {
        for (var i = 0; i < mainChartModel.seriesCount; i++) {
            mainChartModel.setSeries(i, 0)
        }

        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    TitleFrame {
        id: titleFrame
        subject: qsTr("Chart View")
    }

    Rectangle {
        id: bodyFrame
        x: 10
        y: titleFrame.x + titleFrame.height + 20
        width: GConsts.screenWidth - 20
        height: GConsts.screenHeight - y - 10
        color: GConsts.bodyframeColor

        ChartView {
            id: chartView
            //title: "Gas Trend"
            anchors.fill: parent
            antialiasing: true
            backgroundColor: GConsts.bodyframeColor

            property bool openGL: true

            onNeedRender: {
                //console.log("[dbg] on need render")
            }

            ValueAxis {
                id: axisY1
                max: mainChartModel.axisY1Max
                min: mainChartModel.axisY1Min
                labelFormat: "%d"
            }

            ValueAxis {
                id: axisY2
                max: 10
                min: -10
                labelFormat: "%d"
            }

            DateTimeAxis {
                id: axisX
                tickCount: 5
                format: "hh:mm"
                min: Date.fromLocaleString(Qt.locale(), mainChartModel.dateTimeMin, "yyyy-MM-dd hh:mm:ss")
                max: Date.fromLocaleString(Qt.locale(), mainChartModel.dateTimeMax, "yyyy-MM-dd hh:mm:ss")
            }

            LineSeries {
                id: lineSeries1
                name: "gas 1"
                axisX: axisX
                axisY: axisY1
                useOpenGL: chartView.openGL
            }
            LineSeries {
                id: lineSeries2
                name: "gas 2"
                axisX: axisX
                axisY: axisY1
                useOpenGL: chartView.openGL
            }
        }
    }

    function toMsecsSinceEpoch(date) {
        var msecs = date.getTime();
        return msecs;
    }
}
