#ifndef SCREENCAPTUREMODEL_H
#define SCREENCAPTUREMODEL_H

#include <QObject>
#include <QTimer>
#include <QFile>
#include <QTextStream>
#include <QImage>
#include <QMap>

#include <string>
#include <mutex>
#include "dw_types.h"
#include "dw_features.h"

using namespace std;

class BMP
{
public:
    enum{
        WIDTH = 800,
        HEIGHT = 480
    };

    char magic[2]           = {'B', 'M'};
    char size[4]            = {0x00, };
    char reserved1[2]       = {0x00, };
    char reserved2[2]       = {0x00, };
    char offset[4]          = {0x36, 0x00, 0x00, 0x00};

    char headerSize[4]      = {0x28, 0x00, 0x00, 0x00};
    char width[4]           = {0x20, 0x03, 0x00, 0x00};
#if (! F_RUN_ON_WINDOWS)
    char height[4]          = {0xE0, 0x01, 0x00, 0x00};
#else
    char height[4]          = {0x00, 0x00, 0x00, 0x00};
#endif
    char colorPlane[2]      = {0x01, 0x00};
    char pixelBit[2]        = {0x18, 0x00};
    char compression[4]     = {0x00, 0x00, 0x00, 0x00 };
    char imageBitSize[4]    = {0x00, 0x00, 0x00, 0x00 };
    char horResoluition[4]  = {0x00, 0x00, 0x00, 0x00 };
    char verResoluition[4]  = {0x00, 0x00, 0x00, 0x00 };
    char colorPallete[4]    = {0x00, 0x00, 0x00, 0x00 };
    char importantColor[4]  = {0x00, 0x00, 0x00, 0x00 };
};

class ScreenCaptureModel : public QObject
{
    Q_OBJECT

protected:
    ScreenCaptureModel();
    ~ScreenCaptureModel();

public:
    static ScreenCaptureModel* getInstance();

public:
    Q_INVOKABLE void startAllScreenCapture();
    Q_INVOKABLE void startScreenCapture(QString screenName);

public:
    // getter functions

private slots:
    // setter functions

signals:
    void sigEnter(QString id);

public slots:
    void screenTranstionTimer();
    void screenCaptureTimer();

private:
    bool createDir(int type);
    void capture(QString pageName);
    void createHeader(QString path);
    void createScreenImage(QString filePath);
    void RGB565toRGB888(unsigned short *rawData, QString filePath);

private:
    std::mutex      m_lock;

    QTimer          m_screenTranstionTimer;
    QTimer          m_screenCaptureTimer;

    size_t          m_nCurScreenId;
    QString         m_strPath;

    vector<pair<QString, QString>>    m_screenInfo;
};

#endif // SCREENCAPTUREMODEL_H
