#include "ScreenCaptureModel.h"
#include <QDebug>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sstream>
#include <iostream>

#include "dw_features.h"
#include "util/FileUtil.h"
#include "util/LogUtil.h"

ScreenCaptureModel::ScreenCaptureModel()
{
    m_screenInfo.push_back(pair<QString, QString>("qrc:qml/setting/SettingMenu.qml", "SettingMenu"));
    m_screenInfo.push_back(pair<QString, QString>("qrc:qml/setting/MeasuringRange.qml", "MeasuringRange"));
    m_screenInfo.push_back(pair<QString, QString>("qrc:qml/setting/ResponseTime.qml", "ResponseTime"));

    m_screenInfo.push_back(pair<QString, QString>("qrc:qml/calibration/CalibrationMenu.qml", "CalibrationMenu"));

    m_screenInfo.push_back(pair<QString, QString>("qrc:qml/diag/DiagMenu.qml", "DiagMenu"));

    m_screenInfo.push_back(pair<QString, QString>("qrc:qml/sys_info/SystemInfoMenu.qml", "SystemInfoMenu"));
    m_screenInfo.push_back(pair<QString, QString>("qrc:qml/sys_info/Version.qml", "Version"));
    m_screenInfo.push_back(pair<QString, QString>("qrc:qml/sys_info/ScreenCapture.qml", "ScreenCapture"));

    m_screenInfo.push_back(pair<QString, QString>("qrc:qml/CheckPassword.qml", "CheckPassword"));
    m_screenInfo.push_back(pair<QString, QString>("qrc:qml/MainMenu.qml", "MainMenu"));

    // [Note] main screen should be placed at the end of list
    m_screenInfo.push_back(pair<QString, QString>("qrc:qml/MainScreen.qml", "MainScreen"));

    connect(&m_screenTranstionTimer, SIGNAL(timeout()), this, SLOT(screenTranstionTimer()));
    connect(&m_screenCaptureTimer, SIGNAL(timeout()), this, SLOT(screenCaptureTimer()));
    m_nCurScreenId = 0;
}

ScreenCaptureModel::~ScreenCaptureModel()
{
}

ScreenCaptureModel* ScreenCaptureModel::getInstance()
{
    static ScreenCaptureModel  obj;
    return &obj;
}

///////////////////////////////////////////////////////
// invokable functions
///////////////////////////////////////////////////////
void ScreenCaptureModel::startAllScreenCapture()
{
    m_nCurScreenId = 0;
#if (F_RUN_ON_WINDOWS)
    m_screenTranstionTimer.start(10);
#else
    if(createDir(0))
    {
        m_screenTranstionTimer.start(1000);
    }
#endif
}

void ScreenCaptureModel::startScreenCapture(QString screenName)
{
    if(createDir(1))
    {
        capture(screenName.replace(" ", "_"));
    }
}

///////////////////////////////////////////////////////
// getter functions
///////////////////////////////////////////////////////


///////////////////////////////////////////////////////
// setter functions
///////////////////////////////////////////////////////


///////////////////////////////////////////////////////
// signal/slot functions
///////////////////////////////////////////////////////
void ScreenCaptureModel::screenTranstionTimer()
{
    m_screenTranstionTimer.stop();
    if (m_nCurScreenId < m_screenInfo.size())
    {
        sigEnter(m_screenInfo[m_nCurScreenId].first);

        if ( (m_screenInfo[m_nCurScreenId].second == "RawDataChart") ||
             (m_screenInfo[m_nCurScreenId].second == "MainChart") )
        {
            m_screenCaptureTimer.start(2000);
        }
        else
        {
            m_screenCaptureTimer.start(1000);
        }
    }
    else
    {
        system("rm -rf *.bmp & sync");
    }
}

void ScreenCaptureModel::screenCaptureTimer()
{
    m_screenCaptureTimer.stop();
    m_screenTranstionTimer.start(10);
#if (!F_RUN_ON_WINDOWS)
    capture(m_screenInfo[m_nCurScreenId].second);
#endif
    m_nCurScreenId++;
}

///////////////////////////////////////////////////////
// private functions
///////////////////////////////////////////////////////
bool ScreenCaptureModel::createDir(int type)
{
    std::string  timeStamp;
    char         destDir[256] = {0};
    char         usbRootDir[256] = {0};
    bool         ret = dutil::check_dongwoo_usb(usbRootDir);
    if(ret)
    {
        if(type == 0)
        {
            timeStamp = LogUtil::GetInstance()->GetTimeStamp(4);
            sprintf(destDir, "%s/capture/%s/all_%s/",
                    usbRootDir,
                    "0000", //serial num
                    timeStamp.c_str());
        }
        else
        {
            timeStamp = LogUtil::GetInstance()->GetTimeStamp(3);
            sprintf(destDir, "%s/capture/%s/page_%s/",
                    usbRootDir,
                    "0000", //serial num
                    timeStamp.c_str());
        }

        if (dutil::CreateDir(destDir) == false)
        {
            qDebug("err: fail to create dir (%s)", destDir);
        }

        m_strPath = destDir;
    }
    return ret;
}

void ScreenCaptureModel::capture(QString pageName)
{
    QString file_name = QString("%1.bmp").arg(pageName);
    QString path = m_strPath;
    QString f = QString("%1%2").arg(path).arg(file_name);

    //isExistFile(f);
    createHeader(f);
    createScreenImage(f);
    system("sync");
}

void ScreenCaptureModel::createHeader(QString path)
{
    BMP bmp;
    QFile* file = new QFile(path);
    if(file->open(QIODevice::ReadWrite))
    {
        file->write(bmp.magic, sizeof(bmp.magic));
        file->write(bmp.size, sizeof(bmp.size));
        file->write(bmp.reserved1, sizeof(bmp.reserved1));
        file->write(bmp.reserved2, sizeof(bmp.reserved2));
        file->write(bmp.offset, sizeof(bmp.offset));

        file->write(bmp.headerSize, sizeof(bmp.headerSize));
        file->write(bmp.width, sizeof(bmp.width));
#if (! F_RUN_ON_WINDOWS)
        file->write(bmp.height, sizeof(bmp.height));
#else
        QByteArray height;
        height.append(static_cast<char>(0xE0));
        height.append(static_cast<char>(0x01));
        file->write(height, sizeof(height.length()));
#endif

        file->write(bmp.colorPlane, sizeof(bmp.colorPlane));
        file->write(bmp.pixelBit, sizeof(bmp.pixelBit));

        file->write(bmp.compression, sizeof(bmp.compression));
        file->write(bmp.imageBitSize, sizeof(bmp.imageBitSize));
        file->write(bmp.horResoluition, sizeof(bmp.horResoluition));
        file->write(bmp.verResoluition, sizeof(bmp.verResoluition));
        file->write(bmp.colorPallete, sizeof(bmp.colorPallete));
        file->write(bmp.importantColor, sizeof(bmp.importantColor));
    }

    file->setPermissions(QFile::ReadUser|QFile::WriteUser|QFile::WriteUser
                          | QFile::ReadGroup|QFile::ExeGroup
                          | QFile::ReadOther|QFile::ExeOther);

    file->close();
    delete file;
}

void ScreenCaptureModel::createScreenImage(QString filePath)
{
    unsigned short pRaw[BMP::HEIGHT * BMP::WIDTH * 2] = {0x00,};
    QString cmd = QString("cat /dev/fb0");
    FILE* stream = popen(cmd.toUtf8(), "r");
    string result;

    while(!feof(stream) && !ferror(stream))
    {
        (void)fread(pRaw, sizeof(unsigned short), sizeof(pRaw), stream);
    }

    fclose(stream);

    RGB565toRGB888(pRaw, filePath);
}


void ScreenCaptureModel::RGB565toRGB888(unsigned short *rawData, QString filePath)
{
    unsigned char buffData[BMP::HEIGHT * BMP::WIDTH * 3] = {0x00,};

    FILE*   pWriteFile = fopen(filePath.toUtf8(), "ab+");
    size_t  idx = 0;
    for (int y = BMP::HEIGHT - 1; y >= 0; --y)
    {
        for (int x = 0; x < BMP::WIDTH; ++x)
        {
            unsigned short color;

            color = rawData[y * BMP::WIDTH + x];
            buffData[idx++] = ((color & 0x001F) * 527 + 23) >> 6; // B
            buffData[idx++] = (((color & 0x07E0) >> 6) * 527 + 23) >> 6; // G
            buffData[idx++] = (((color & 0xF800) >> 11) * 527 + 23) >> 6; // R
        }
    }

    fwrite(buffData, sizeof(unsigned char), idx, pWriteFile);
    fclose(pWriteFile);
}
