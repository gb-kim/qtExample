#ifndef FPGAUPDATEMODEL_H
#define FPGAUPDATEMODEL_H

#include <mutex>
#include <QObject>
#include "dw_features.h"
//#include "util/AppReleaseUtil.h"

class FpgaUpdateModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int fileSize       READ getFileSize       WRITE setFileSize       NOTIFY fileSizeChanged)
    Q_PROPERTY(int writeFileSize  READ getWriteFileSize  WRITE setWriteFileSize  NOTIFY writeFileSizeChanged)

protected:
    FpgaUpdateModel();
    ~FpgaUpdateModel();

public:
    static FpgaUpdateModel* getInstance();

public:
    Q_INVOKABLE void updateFirmware(QString path);
    Q_INVOKABLE QList<QString> getFpgaNameList();
    Q_INVOKABLE QList<QString> getFpgaPathList();

public:
    int getFileSize();
    int getWriteFileSize();

public slots:
    void setFileSize(int nVal);
    void setWriteFileSize(int nVal);

signals:
    void fileSizeChanged();
    void writeFileSizeChanged();

private:
    std::mutex      m_lock;

    int             m_nTotalFileSize;
    int             m_nWriteFileSize;
};

#endif // FPGAUPDATEMODEL_H
