#include "MeasuringRangeModel.h"
#include "dw_features.h"
#include "dw_types.h"
//#include "cfgmgr/CfgMgr.h"
#include "ConBufMgr.h"
#include "util/TimeUtil.h"
#include <QDebug>
#include <time.h>

MeasuringRangeModel::MeasuringRangeModel()
{
    for (int32_t i = 0; i < dwtype::GAS_TYPE_MAX; i++)
    {
        m_lstGasName.push_back(ConBufMgr::GetItemName(static_cast<dwtype::GAS_TYPE>(i)).c_str());

//        m_lstRangeMin.push_back(CFG_GAS[i]->GetMeasuringRangeMin());
//        m_lstRangeMax.push_back(CFG_GAS[i]->GetMeasuringRangeMax());
        m_lstRangeMin.push_back(0);
        m_lstRangeMax.push_back(100);

        if (i == dwtype::GAS_O2b)
            m_lstGasUnit.append("%");
        else
            m_lstGasUnit.append("m/s");
    } // end of for loop
}

MeasuringRangeModel::~MeasuringRangeModel()
{
}

MeasuringRangeModel* MeasuringRangeModel::getInstance()
{
    static MeasuringRangeModel  obj;
    return &obj;
}

///////////////////////////////////////////////////////
// invokable functions
///////////////////////////////////////////////////////
void MeasuringRangeModel::reloadConfig()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    for (int32_t i = 0; i < dwtype::GAS_TYPE_MAX; i++)
    {
//        m_lstRangeMin[i] = CFG_GAS[i]->GetMeasuringRangeMin();
//        m_lstRangeMax[i] = CFG_GAS[i]->GetMeasuringRangeMax();
    }
}

void MeasuringRangeModel::updateConfig()
{
//    std::lock_guard<std::mutex>  lg(m_lock);
//    for (int32_t i = 0; i < dwtype::GAS_TYPE_MAX; i++)
//    {
//        CFG_GAS[i]->SetMeasuringRangeMin(m_lstRangeMin[i], false);
//        CFG_GAS[i]->SetMeasuringRangeMax(m_lstRangeMax[i], false);
//    }
//    CFG_SAVE();
}

///////////////////////////////////////////////////////
// getter functions
///////////////////////////////////////////////////////
QList<QString> MeasuringRangeModel::getGasName()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<QString> ret = m_lstGasName;
    return ret;
}

QList<double> MeasuringRangeModel::getRangeMin()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<double> ret = m_lstRangeMin;
    return ret;
}

QList<double> MeasuringRangeModel::getRangeMax()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<double> ret = m_lstRangeMax;
    return ret;
}

QList<QString> MeasuringRangeModel::getGasUnit()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<QString> ret = m_lstGasUnit;
    return ret;
}

///////////////////////////////////////////////////////
// setter functions
///////////////////////////////////////////////////////
void MeasuringRangeModel::setGasName(QList<QString> arr)
{
    if (m_lstGasName != arr)
    {
        m_lock.lock();
        m_lstGasName = arr;
        m_lock.unlock();
        emit gasNameChanged();
    }
}

void MeasuringRangeModel::setRangeMin(QList<double> arr)
{
    if (m_lstRangeMin != arr)
    {
        m_lock.lock();
        m_lstRangeMin = arr;
        m_lock.unlock();
        emit rangeMinChanged();
    }
}

void MeasuringRangeModel::setRangeMax(QList<double> arr)
{
    if (m_lstRangeMax != arr)
    {
        m_lock.lock();
        m_lstRangeMax = arr;
        m_lock.unlock();
        emit rangeMaxChanged();
    }
}

void MeasuringRangeModel::setGasUnit(QList<QString> arr)
{
    if (m_lstGasUnit != arr)
    {
        m_lock.lock();
        m_lstGasUnit = arr;
        m_lock.unlock();
        emit gasUnitChanged();
    }
}
