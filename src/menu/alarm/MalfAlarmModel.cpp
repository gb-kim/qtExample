#include "MalfAlarmModel.h"
#include "dw_features.h"
#include "dw_types.h"
#include "util/TimeUtil.h"
#include <QDebug>
#include <time.h>

MalfAlarmModel::MalfAlarmModel()
{
    m_nAlarmCount = 0;

    for (int32_t i = 0; i < ALARM_TYPE_MAX; i++)
    {
        m_bAlarmState[i]  = false;
        m_nRisingTime[i]  = -1;
        m_nFallingTime[i] = -1;
    }
}

MalfAlarmModel::~MalfAlarmModel()
{
}

MalfAlarmModel* MalfAlarmModel::getInstance()
{
    static MalfAlarmModel  obj;
    return &obj;
}

///////////////////////////////////////////////////////
// invokable functions
///////////////////////////////////////////////////////
void MalfAlarmModel::clearAlarm()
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

int MalfAlarmModel::getRisingAlarmCount()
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
int MalfAlarmModel::getAlarmCount()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    int ret = m_nAlarmCount;
    return ret;
}

QList<QString> MalfAlarmModel::getAlarmName()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<QString> ret = m_lstAlarmName;
    return ret;
}

QList<QString> MalfAlarmModel::getRisingTime()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<QString> ret = m_lstRisingTime;
    return ret;
}

QList<QString> MalfAlarmModel::getFallingTime()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<QString> ret = m_lstFallingTime;
    return ret;
}

///////////////////////////////////////////////////////
// setter functions
///////////////////////////////////////////////////////
void MalfAlarmModel::setAlarmCount(int cnt)
{
    if (m_nAlarmCount != cnt)
    {
        m_lock.lock();
        m_nAlarmCount = cnt;
        m_lock.unlock();
        emit alarmCountChanged();
    }
}

void MalfAlarmModel::setAlarmName(QList<QString> arr)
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

void MalfAlarmModel::setRisingTime(QList<QString> arr)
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

void MalfAlarmModel::setFallingTime(QList<QString> arr)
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
void MalfAlarmModel::setAlarm(AlarmType type)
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

void MalfAlarmModel::unsetAlarm(AlarmType type)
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

void MalfAlarmModel::updateAlarmList()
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

QString MalfAlarmModel::getAlarmName(AlarmType type)
{
    QString  str = "";

    switch (type)
    {

    case ALARM_MEASURING_RANGE_OVER_FL1:
        str = "Measuring Range Over(FL1)";
        break;
    case ALARM_MEASURING_RANGE_OVER_O2b:
        str = "Measuring Range Over(O2b)";
        break;

    case ALARM_PROBE_TEMPERATURE:
        str = "Probe Temp";
        break;
    case ALARM_CHAMBER_TEMPERATURE:
        str = "Chamber Temp";
        break;
    case ALARM_PROBE_PURGE_OFF:
        str = "Probe Purge Off";
        break;
    case ALARM_IOB_COMM:
        str = "IOB COMM";
        break;
    case ALARM_SB_COMM:
        str = "SB COMM";
        break;
    case ALARM_ACU_MOTOR_COMM:
        str = "ACU Motor";
        break;
    case ALARM_SPECTROSCOPE_MOTOR_COMM:
        str = "Spectroscope Motor";
        break;
    default:
        str = "undefined";
        break;
    }
    return str;
}

QString MalfAlarmModel::getTimeString(time_t t)
{
    char         buf[50] = { 0 };
    struct tm    ltime;

    if (t == -1) return "";

    dutil::localtime_r(&t, &ltime);
    strftime(buf, sizeof(buf), "%y/%m/%d/ %H:%M:%S", &ltime);
    return buf;
}
