#ifndef MEASURINGRANGEMODEL_H
#define MEASURINGRANGEMODEL_H

#include <mutex>
#include <QObject>
#include "dw_types.h"

class MeasuringRangeModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QList<QString>  gasName   READ getGasName   WRITE setGasName   NOTIFY gasNameChanged)
    Q_PROPERTY(QList<double>   rangeMin  READ getRangeMin  WRITE setRangeMin  NOTIFY rangeMinChanged)
    Q_PROPERTY(QList<double>   rangeMax  READ getRangeMax  WRITE setRangeMax  NOTIFY rangeMaxChanged)
    Q_PROPERTY(QList<QString>  gasUnit   READ getGasUnit   WRITE setGasUnit   NOTIFY gasUnitChanged)

protected:
    MeasuringRangeModel();
    ~MeasuringRangeModel();

public:
    static MeasuringRangeModel* getInstance();

public:
    Q_INVOKABLE void reloadConfig();
    Q_INVOKABLE void updateConfig();

public:
    QList<QString> getGasName();
    QList<double>  getRangeMin();
    QList<double>  getRangeMax();
    QList<QString> getGasUnit();

private slots:
    void setGasName(QList<QString> arr);
    void setRangeMin(QList<double> arr);
    void setRangeMax(QList<double> arr);
    void setGasUnit(QList<QString> arr);

signals:
    void gasNameChanged();
    void rangeMinChanged();
    void rangeMaxChanged();
    void gasUnitChanged();

private:
    std::mutex      m_lock;

    QList<QString>  m_lstGasName;
    QList<double>   m_lstRangeMin;
    QList<double>   m_lstRangeMax;
    QList<QString>  m_lstGasUnit;
};

#endif // MEASURINGRANGEMODEL_H
