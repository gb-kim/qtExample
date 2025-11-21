#include "CommonModel.h"
//#include "cfgmgr/CfgMgr.h"
#include "util/LogUtil.h"
#include "util/FileUtil.h"
#include <string>
#include <QDir>

CommonModel::CommonModel()
{
    char     pBuf[10] = {0};
    //CFG_PINCODE->GetPinCode(pBuf, nBuf);
    strcpy(pBuf, "111222");
    m_strPinCode = pBuf;

    m_bWarmUpFlag = true;
    m_bUserLock = false;
    m_bEngLock = true;
    m_strUsbRoot = "null";

#if (F_RUN_ON_WINDOWS)
    m_bUserLock = false;
    m_bEngLock = false;
#endif

    m_tickAlive.SetExpiredPeriod(5); // 5 sec tick
}

CommonModel::~CommonModel()
{
}

CommonModel* CommonModel::getInstance()
{
    static CommonModel  obj;
    return &obj;
}

///////////////////////////////////////////////////////
// invokable functions
///////////////////////////////////////////////////////
void CommonModel::logDBG(QString str)
{
    qDebug("%s", str.toStdString().c_str());
    LOG_DBG1("%s", str.toStdString().c_str());
}

void CommonModel::kickOffWatchdogTick()
{
    //qDebug("kick off ui watch-dog tick");
    m_tickAlive.ResetStartTime();
}

bool CommonModel::isExpiredWatchdogTick()
{
    return m_tickAlive.CheckExpired();
}

bool CommonModel::scanUSB()
{
    return true;
}

bool CommonModel::unmountUSB()
{
    return true;
}

///////////////////////////////////////////////////////
// getter functions
///////////////////////////////////////////////////////
QString CommonModel::getPageName()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QString  ret = m_strPageName;
    return ret;
}
bool CommonModel::getWarmUpFlag()
{
    return m_bWarmUpFlag;
}
bool CommonModel::getUserLock()
{
    return m_bUserLock;
}
bool CommonModel::getEngLock()
{
    return m_bEngLock;
}
QString CommonModel::getPinCode()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QString  ret = m_strPinCode;
    return ret;
}
QString CommonModel::getUsbRoot()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QString  ret = m_strUsbRoot;
    return ret;
}

///////////////////////////////////////////////////////
// setter functions
///////////////////////////////////////////////////////
void CommonModel::setPageName(QString val)
{
    if (val != m_strPageName)
    {
        m_lock.lock();
        m_strPageName = val;
        m_lock.unlock();
        emit pageNameChanged();
    }
}

void CommonModel::setWarmUpFlag(bool val)
{
    if (val != m_bWarmUpFlag)
    {
        m_bWarmUpFlag = val;
        emit warmUpFlagChanged();
    }
}

void CommonModel::setUserLock(bool val)
{
    if (val != m_bUserLock)
    {
        m_bUserLock = val;
        emit userLockChanged();
    }
}

void CommonModel::setEngLock(bool val)
{
    if (val != m_bEngLock)
    {
        m_bEngLock = val;
        emit engLockChanged();
    }
}

void CommonModel::setPinCode(QString val)
{
    if (val != m_strPinCode)
    {
        std::string stdStr = val.toStdString();
        //CFG_PINCODE->SetPinCode(stdStr.c_str(), static_cast<int32_t>(stdStr.length()));

        m_lock.lock();
        m_strPinCode = val;
        m_lock.unlock();
        emit pinCodeChanged();
    }
}

void CommonModel::setUsbRoot(QString val)
{
    if (val != m_strUsbRoot)
    {
        m_lock.lock();
        m_strUsbRoot = val;
        m_lock.unlock();
        emit usbRootChanged();
    }
}
