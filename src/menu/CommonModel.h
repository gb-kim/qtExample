#ifndef COMMONMODEL_H
#define COMMONMODEL_H

#include <mutex>
#include <QObject>
#include "util/TimeUtil.h"

class CommonModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString pageName    READ getPageName    WRITE setPageName    NOTIFY pageNameChanged)
    Q_PROPERTY(bool    warmUpFlag  READ getWarmUpFlag  WRITE setWarmUpFlag  NOTIFY warmUpFlagChanged)
    Q_PROPERTY(bool    userLock    READ getUserLock    WRITE setUserLock    NOTIFY userLockChanged)
    Q_PROPERTY(bool    engLock     READ getEngLock     WRITE setEngLock     NOTIFY engLockChanged)
    Q_PROPERTY(QString pinCode     READ getPinCode     WRITE setPinCode     NOTIFY pinCodeChanged)
    Q_PROPERTY(QString usbRoot     READ getUsbRoot     WRITE setUsbRoot     NOTIFY usbRootChanged)

protected:
    CommonModel();
    ~CommonModel();

public:
    static CommonModel* getInstance();

public:
    Q_INVOKABLE void logDBG(QString str);
    Q_INVOKABLE void kickOffWatchdogTick();
    Q_INVOKABLE bool isExpiredWatchdogTick();
    Q_INVOKABLE bool scanUSB();
    Q_INVOKABLE bool unmountUSB();

public:
    QString getPageName();
    bool    getWarmUpFlag();
    bool    getUserLock();
    bool    getEngLock();
    QString getPinCode();
    QString getUsbRoot();

public slots:
    void setPageName(QString val);
    void setWarmUpFlag(bool val);
    void setUserLock(bool val);
    void setEngLock(bool val);
    void setPinCode(QString val);
    void setUsbRoot(QString val);

signals:
    void pageNameChanged();
    void warmUpFlagChanged();
    void userLockChanged();
    void engLockChanged();
    void pinCodeChanged();
    void usbRootChanged();

private:
    std::mutex    m_lock;

    QString       m_strPageName;
    bool          m_bWarmUpFlag;
    bool          m_bUserLock;
    bool          m_bEngLock;
    QString       m_strPinCode;
    QString       m_strUsbRoot;

    TimeTick      m_tickAlive;
};

#endif // COMMONMODEL_H
