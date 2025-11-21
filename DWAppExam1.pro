QT += quick
QT += serialport
QT += charts
#QT += virtualkeyboard

CONFIG += c++11

LIBS += -lmodbus
LIBS += -lusb-1.0

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Refer to the documentation for the
# deprecated API to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

INCLUDEPATH += src

SOURCES += \
    src/ConBufMgr.cpp \
    src/GlobalVariable.cpp \
    src/main.cpp \
    src/menu/CommonModel.cpp \
    src/menu/MainChartModel.cpp \
    src/menu/MainScreenModel.cpp \
    src/menu/alarm/MalfAlarmModel.cpp \
    src/menu/alarm/WarningAlarmModel.cpp \
    src/menu/setting/MeasuringRangeModel.cpp \
    src/menu/setting/ResponseTimeModel.cpp \
    src/menu/sys_info/FpgaUpdateModel.cpp \
    src/menu/sys_info/ScreenCaptureModel.cpp \
    src/menu/sys_info/VersionModel.cpp \
    src/packet/PacketBase.cpp \
    src/packet/PacketParser.cpp \
    src/packet/hart_board/HartBoardInitReq.cpp \
    src/packet/hart_board/HartCmdReq.cpp \
    src/packet/hart_board/HartCmdRes.cpp \
    src/thread/ExamThread.cpp \
    src/thread/GasFlowMeterThread.cpp \
    src/thread/RS485MasterThread.cpp \
    src/thread/TempCtrlThread.cpp \
    src/thread/WorkerThread.cpp \
    src/thread/base/BaseSerial.cpp \
    src/thread/base/BaseThread.cpp \
    src/thread/base/BaseUsb.cpp \
    src/util/BackTrace.cpp \
    src/util/BitUtil.cpp \
    src/util/FileUtil.cpp \
    src/util/LogUtil.cpp \
    src/util/MiscUtil.cpp \
    src/util/NumUtil.cpp \
    src/util/StrUtil.cpp \
    src/util/TimeUtil.cpp \
    src/util/aes.cpp \
    src/util/base64.cpp \
    src/util/crc32.cpp \
    src/util/filter/Kalman.cpp \
    src/util/filter/SMA.cpp

RESOURCES += qml.qrc

# Additional import path used to resolve QML modules in Qt Creator's code model
QML_IMPORT_PATH =

# Additional import path used to resolve QML modules just for Qt Quick Designer
QML_DESIGNER_IMPORT_PATH =

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

HEADERS += \
    src/ConBufMgr.h \
    src/GlobalVariable.h \
    src/dw_features.h \
    src/dw_types.h \
    src/menu/CommonModel.h \
    src/menu/MainChartModel.h \
    src/menu/MainScreenModel.h \
    src/menu/alarm/MalfAlarmModel.h \
    src/menu/alarm/WarningAlarmModel.h \
    src/menu/setting/MeasuringRangeModel.h \
    src/menu/setting/ResponseTimeModel.h \
    src/menu/sys_info/FpgaUpdateModel.h \
    src/menu/sys_info/ScreenCaptureModel.h \
    src/menu/sys_info/VersionModel.h \
    src/packet/PacketBase.h \
    src/packet/PacketParser.h \
    src/packet/PacketType.h \
    src/packet/hart_board/HartBoardInitReq.h \
    src/packet/hart_board/HartCmdReq.h \
    src/packet/hart_board/HartCmdRes.h \
    src/thread/ExamThread.h \
    src/thread/GasFlowMeterThread.h \
    src/thread/IFaceSingleton.h \
    src/thread/RS485MasterThread.h \
    src/thread/TempCtrlThread.h \
    src/thread/WorkerThread.h \
    src/thread/base/BaseSerial.h \
    src/thread/base/BaseThread.h \
    src/thread/base/BaseUsb.h \
    src/util/BackTrace.h \
    src/util/BitUtil.h \
    src/util/FileUtil.h \
    src/util/LogUtil.h \
    src/util/MiscUtil.h \
    src/util/NumUtil.h \
    src/util/Singleton.h \
    src/util/StrUtil.h \
    src/util/TimeUtil.h \
    src/util/aes.h \
    src/util/base64.h \
    src/util/crc32.h \
    src/util/filter/Kalman.h \
    src/util/filter/SMA.h \
    src/util/squeue.h


DISTFILES +=


win32 {
    message(build target: windows platform)
    LIBS -= -lmodbus
    LIBS -= -lusb-1.0

    SOURCES -= src/modbus/CModbus.cpp

    HEADERS -= src/modbus/CModbus.h
}
else {
    equals(QMAKE_CXX, "/opt/toolchain/imx6q/dongwoo_integrated/bin/arm-buildroot-linux-gnueabihf-g++") {
        message(build target: arm integrated board)
    }
    else {
        message(build target: desktop linux)
        # add modbus lib path
        QMAKE_LFLAGS += -L/usr/local/lib
    }
}


QMAKE_CFLAGS -= -Os
QMAKE_CXXFLAGS -= -Os

#QMAKE_CFLAGS_RELEASE -= -O1
#QMAKE_CFLAGS_RELEASE -= -O2
#QMAKE_CFLAGS_RELEASE -= -O3

#QMAKE_CXXFLAGS_RELEASE -= -O1
#QMAKE_CXXFLAGS_RELEASE -= -O2
#QMAKE_CXXFLAGS_RELEASE -= -O3
