#ifndef WARNINGALARMMODEL_H
#define WARNINGALARMMODEL_H

#include <mutex>
#include <QObject>
#include "dw_types.h"

class WarningAlarmModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int             alarmCount   READ getAlarmCount   WRITE setAlarmCount   NOTIFY alarmCountChanged)
    Q_PROPERTY(QList<QString>  alarmName    READ getAlarmName    WRITE setAlarmName    NOTIFY alarmNameChanged)
    Q_PROPERTY(QList<QString>  risingTime   READ getRisingTime   WRITE setRisingTime   NOTIFY risingTimeChanged)
    Q_PROPERTY(QList<QString>  fallingTime  READ getFallingTime  WRITE setFallingTime  NOTIFY fallingTimeChanged)

protected:
    WarningAlarmModel();
    ~WarningAlarmModel();

public:
    static WarningAlarmModel* getInstance();

public:
    Q_INVOKABLE void clearAlarm();
    Q_INVOKABLE int  getRisingAlarmCount();

public:
    int              getAlarmCount();
    QList<QString>   getAlarmName();
    QList<QString>   getRisingTime();
    QList<QString>   getFallingTime();

private slots:
    void setAlarmCount(int cnt);
    void setAlarmName(QList<QString> arr);
    void setRisingTime(QList<QString> arr);
    void setFallingTime(QList<QString> arr);

signals:
    void alarmCountChanged();
    void alarmNameChanged();
    void risingTimeChanged();
    void fallingTimeChanged();

private:
    std::mutex      m_lock;

    int             m_nAlarmCount;
    QList<QString>  m_lstAlarmName;
    QList<QString>  m_lstRisingTime;
    QList<QString>  m_lstFallingTime;

public:
    typedef enum
    {
        WARNING_RANGE_OVER_FL1, // FL1 gas measuring range over
        WARNING_RANGE_OVER_O2b, // O2b gas measuring range over

        WARNING_XX_1,  // will be removed
        WARNING_XX_2,  // will be removed
        WARNING_XX_3,  // will be removed
        WARNING_XX_4,  // will be removed
        ALARM_TYPE_MAX,
    } AlarmType;

    void setAlarm(AlarmType type);
    void unsetAlarm(AlarmType type);

private:
    void    updateAlarmList();
    QString getAlarmName(AlarmType type);
    QString getTimeString(time_t t);

private:
    bool    m_bAlarmState[ALARM_TYPE_MAX];
    time_t  m_nRisingTime[ALARM_TYPE_MAX];
    time_t  m_nFallingTime[ALARM_TYPE_MAX];
};

#endif // WARNINGALARMMODEL_H
