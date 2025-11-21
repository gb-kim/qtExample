#ifndef RESPONSETIMEMODEL_H
#define RESPONSETIMEMODEL_H

#include <mutex>
#include <QObject>
#include "dw_types.h"

class ResponseTimeModel : public QObject
{
    Q_OBJECT

protected:
    ResponseTimeModel();
    ~ResponseTimeModel();

public:
    static ResponseTimeModel* getInstance();

public:
    Q_INVOKABLE int  getResponseTime();
    Q_INVOKABLE void updateResponseTime(int responseTime);

public:
    // getter functions

private slots:
    // setter functions

signals:
    // signal functions

private:
    std::mutex      m_lock;
};

#endif // RESPONSETIMEMODEL_H
