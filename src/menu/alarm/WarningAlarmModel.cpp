#include "WarningAlarmModel.h"
#include "dw_features.h"
#include "dw_types.h"
#include "util/TimeUtil.h"
#include <QDebug>
#include <time.h>

WarningAlarmModel::WarningAlarmModel()
{
    m_nAlarmCount = 0;

    for (int32_t i = 0; i < ALARM_TYPE_MAX; i++)
    {
        m_bAlarmState[i]  = false;
        m_nRisingTime[i]  = -1;
        m_nFallingTime[i] = -1;
    }
}

WarningAlarmModel::~WarningAlarmModel()
{
}

WarningAlarmModel* WarningAlarmModel::getInstance()
{
    static WarningAlarmModel  obj;
    return &obj;
}

///////////////////////////////////////////////////////
// invokable functions
///////////////////////////////////////////////////////
void WarningAlarmModel::clearAlarm()
{
    m_lock.lock();

    for (int32_t i = 0; i < ALARM_TYPE_MAX; i++)
    {
        m_bAlarmState[i]  = false;
        m_nRisingTime[i]  = -1;
        m_nFallingTime[i] = -1;
    }

    m_nAlarmCount = 0;
    m_lstAlarmName.clear();
    m_lstRisingTime.clear();
    m_lstFallingTime.clear();

    m_lock.unlock();

    emit alarmCountChanged();
    emit alarmNameChanged();
    emit risingTimeChanged();
    emit fallingTimeChanged();
}

int WarningAlarmModel::getRisingAlarmCount()
{
    int  cnt = 0;
    for (int i = 0; i < ALARM_TYPE_MAX; i++)
    {
        if (m_bAlarmState[i])
            cnt++;
    }
    return cnt;
}

///////////////////////////////////////////////////////
// getter functions
///////////////////////////////////////////////////////
int WarningAlarmModel::getAlarmCount()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    int ret = m_nAlarmCount;
    return ret;
}

QList<QString> WarningAlarmModel::getAlarmName()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<QString> ret = m_lstAlarmName;
    return ret;
}

QList<QString> WarningAlarmModel::getRisingTime()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<QString> ret = m_lstRisingTime;
    return ret;
}

QList<QString> WarningAlarmModel::getFallingTime()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<QString> ret = m_lstFallingTime;
    return ret;
}

///////////////////////////////////////////////////////
// setter functions
///////////////////////////////////////////////////////
void WarningAlarmModel::setAlarmCount(int cnt)
{
    if (m_nAlarmCount != cnt)
    {
        m_lock.lock();
        m_nAlarmCount = cnt;
        m_lock.unlock();
        emit alarmCountChanged();
    }
}

void WarningAlarmModel::setAlarmName(QList<QString> arr)
{
    setAlarmCount(arr.size());
    if (m_lstAlarmName != arr)
    {
        m_lock.lock();
        m_lstAlarmName = arr;
        m_lock.unlock();
        emit alarmNameChanged();
    }
}

void WarningAlarmModel::setRisingTime(QList<QString> arr)
{
    setAlarmCount(arr.size());
    if (m_lstRisingTime != arr)
    {
        m_lock.lock();
        m_lstRisingTime = arr;
        m_lock.unlock();
        emit risingTimeChanged();
    }
}

void WarningAlarmModel::setFallingTime(QList<QString> arr)
{
    setAlarmCount(arr.size());
    if (m_lstFallingTime != arr)
    {
        m_lock.lock();
        m_lstFallingTime = arr;
        m_lock.unlock();
        emit fallingTimeChanged();
    }
}

///////////////////////////////////////////////////////
// alarm functions
///////////////////////////////////////////////////////
void WarningAlarmModel::setAlarm(AlarmType type)
{
    time_t  now;

    m_lock.lock();
    if (m_bAlarmState[type] != true)
    {
        time(&now);
        m_bAlarmState[type]  = true;
        m_nRisingTime[type]  = now;
        m_nFallingTime[type] = -1;

    }
    m_lock.unlock();

    updateAlarmList();
}

void WarningAlarmModel::unsetAlarm(AlarmType type)
{
    time_t  now;

    m_lock.lock();
    if (m_bAlarmState[type] != false)
    {
        time(&now);
        m_bAlarmState[type]  = false;
        m_nFallingTime[type] = now;
    }
    m_lock.unlock();

    updateAlarmList();
}

void WarningAlarmModel::updateAlarmList()
{
    int32_t         cnt = 0;
    QList<QString>  lstAlarmName;
    QList<QString>  lstRisingTime;
    QList<QString>  lstFallingTime;

    for (int32_t i = 0; i < ALARM_TYPE_MAX; i++)
    {
        if (m_nRisingTime[i] != -1)
        {
            cnt++;
            lstAlarmName.push_back(getAlarmName(static_cast<AlarmType>(i)));
            lstRisingTime.push_back(getTimeString(m_nRisingTime[i]));
            lstFallingTime.push_back(getTimeString(m_nFallingTime[i]));
        }
    }

    setAlarmCount(cnt);
    setAlarmName(lstAlarmName);
    setRisingTime(lstRisingTime);
    setFallingTime(lstFallingTime);
}

QString WarningAlarmModel::getAlarmName(AlarmType type)
{
    QString  str = "";

    switch (type)
    {
    case WARNING_RANGE_OVER_FL1:
        str = "Warning Range Over(FL1)";
        break;
    case WARNING_RANGE_OVER_O2b:
        str = "Warning Range Over(O2b)";
        break;
    default:
        str = "undefined";
        break;
    }
    return str;
}

QString WarningAlarmModel::getTimeString(time_t t)
{
    char         buf[50] = { 0 };
    struct tm    ltime;

    if (t == -1) return "";

    dutil::localtime_r(&t, &ltime);
    strftime(buf, sizeof(buf), "%y/%m/%d/ %H:%M:%S", &ltime);
    return buf;
}
