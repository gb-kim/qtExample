#include "FpgaUpdateModel.h"
#include "dw_features.h"
#include "dw_types.h"
#include "GlobalVariable.h"
#include "menu/CommonModel.h"
//#include "cfgmgr/CfgMgr.h"
#include "util/LogUtil.h"
#include "util/FileUtil.h"
//#include "util/AppReleaseUtil.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#if (! F_RUN_ON_WINDOWS)
#include <sys/reboot.h>
#endif

#include <string>
#include <QDir>

FpgaUpdateModel::FpgaUpdateModel()
{
    m_nTotalFileSize = 0;
    m_nWriteFileSize = 0;
}

FpgaUpdateModel::~FpgaUpdateModel()
{
}

FpgaUpdateModel* FpgaUpdateModel::getInstance()
{
    static FpgaUpdateModel  obj;
    return &obj;
}

///////////////////////////////////////////////////////
// invokable functions
///////////////////////////////////////////////////////
void FpgaUpdateModel::updateFirmware(QString path)
{
    std::string  strPath = path.toStdString();
    qDebug("[dbg] fpga path: %s", strPath.c_str());
    GlobalVariable::GetInstance()->SetFpgaBinPath(strPath);
    GlobalVariable::GetInstance()->SetFpgaUpdate(true);
    return;
}

QList<QString> FpgaUpdateModel::getFpgaNameList()
{
    QString         path;
    std::string     strPath;
    QList<QString>  nameList;
    QDir     dir;
    QString  usbRoot = CommonModel::getInstance()->getUsbRoot();
    if (usbRoot != "null")
    {
        dir.setPath(usbRoot);
        dir.setNameFilters(QStringList() << "*.bit");
        dir.setFilter(QDir::Files);

        QFileInfoList fileInfoList = dir.entryInfoList();
        for (int i = 0; i < fileInfoList.size(); ++i)
        {
            QFileInfo fInfo = fileInfoList.at(i);
            nameList.push_back(fInfo.fileName());
        }
    }
    return nameList;
}

QList<QString> FpgaUpdateModel::getFpgaPathList()
{
    QString         path;
    std::string     strPath;
    QList<QString>  pathList;
    QDir     dir;
    QString  usbRoot = CommonModel::getInstance()->getUsbRoot();
    if (usbRoot != "null")
    {
        dir.setPath(usbRoot);
        dir.setNameFilters(QStringList() << "*.bit");
        dir.setFilter(QDir::Files);

        QFileInfoList fileInfoList = dir.entryInfoList();
        for (int i = 0; i < fileInfoList.size(); ++i)
        {
            QFileInfo fInfo = fileInfoList.at(i);

            path    = fInfo.absoluteFilePath();
            strPath = path.toStdString();
            pathList.push_back(path);
        }
    }
    return pathList;
}

///////////////////////////////////////////////////////
// getter functions
///////////////////////////////////////////////////////
int FpgaUpdateModel::getFileSize()
{
    return m_nTotalFileSize;
}

int FpgaUpdateModel::getWriteFileSize()
{
    return m_nWriteFileSize;
}

///////////////////////////////////////////////////////
// setter functions
///////////////////////////////////////////////////////
void FpgaUpdateModel::setFileSize(int nVal)
{
    m_nTotalFileSize = nVal;
    emit fileSizeChanged();
}

void FpgaUpdateModel::setWriteFileSize(int nVal)
{
    m_nWriteFileSize = nVal;
    emit writeFileSizeChanged();
}

///////////////////////////////////////////////////////
// internal private functions
///////////////////////////////////////////////////////
