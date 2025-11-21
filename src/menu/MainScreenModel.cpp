#include "MainScreenModel.h"
#include "dw_features.h"
#include "dw_types.h"
#include "GlobalVariable.h"
#include "ConBufMgr.h"
#include "util/NumUtil.h"
//#include "cfgmgr/CfgMgr.h"
#include <cmath>

MainScreenModel::MainScreenModel()
{
    m_fSbTemp = 0.0;

    for (int32_t i = 0; i < dwtype::GAS_TYPE_MAX; i++)
    {
        m_lstUseFlag.push_back(true);
        m_lstConName.push_back(ConBufMgr::GetItemName(static_cast<dwtype::GAS_TYPE>(i)).c_str());
        m_lstConValue.push_back(0.0);

        if (i == dwtype::GAS_O2b)
            m_lstConUnit.append("%");
        else
            m_lstConUnit.append("m/s");
    } // end of for loop

    m_lstSigName.push_back("REF");
    m_lstSigName.push_back("CO2");
    m_lstSigName.push_back("CO");
    m_lstSigName.push_back("NOX");

    m_fVelocitySound  = 0.0;
    m_fVelocityGas    = 0.0;
    m_fCalculatedTemp = 0.0;
    m_fRsq0 = 0.0;
    m_fRsq1 = 0.0;
    m_fAdcDelay = 0.0;
    m_fdevDelayTime0 = 0.0;
    m_fdevDelayTime1 = 0.0;
    m_fDeadZoneTime  = 0.0;
    m_fTof0 = 0.0;
    m_fTof1 = 0.0;
    m_fTof0Marker = 0.0;
    m_fTof1Marker = 0.0;
    m_fVelCoeff0 = 0;
    m_fVelCoeff1 = 1;
}

MainScreenModel::~MainScreenModel()
{
}

MainScreenModel* MainScreenModel::getInstance()
{
    static MainScreenModel  obj;
    return &obj;
}

///////////////////////////////////////////////////////
// invokable functions
///////////////////////////////////////////////////////
double MainScreenModel::getDcpPressure()
{
    return GVAR->GetDcpPressure();
}

int MainScreenModel::getGfmMode()
{
    return 4;
}

void MainScreenModel::setGfmMode(int mode)
{
    DW_UNUSED(mode);
}

///////////////////////////////////////////////////////
// getter functions
///////////////////////////////////////////////////////
QList<bool> MainScreenModel::getUseFlag()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<bool>  ret = m_lstUseFlag;
    return ret;
}

QList<QString> MainScreenModel::getConName()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<QString>  ret = m_lstConName;
    return ret;
}

QList<double> MainScreenModel::getConValue()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<double> ret = m_lstConValue;
    return ret;
}

QList<QString> MainScreenModel::getConUnit()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<QString>  ret = m_lstConUnit;
    return ret;
}

QList<QString> MainScreenModel::getSigName()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QList<QString> ret = m_lstSigName;
    return ret;
}

QString MainScreenModel::getDateTime()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QString  ret = m_strDateTime;
    return ret;
}

double MainScreenModel::getSbTemp()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fSbTemp;
    return ret;
}

double MainScreenModel::getVelocitySound()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fVelocitySound;
    return ret;
}

double MainScreenModel::getVelocityGas()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fVelocityGas;
    return ret;
}

double MainScreenModel::getCalculatedTemp()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fCalculatedTemp;
    return ret;
}

double MainScreenModel::getRsq0()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fRsq0;
    return ret;
}

double MainScreenModel::getRsq1()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fRsq1;
    return ret;
}

double MainScreenModel::getAdcDelay()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fAdcDelay;
    return ret;
}

double MainScreenModel::getDevDelayTime0()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fdevDelayTime0;
    return ret;
}

double MainScreenModel::getDevDelayTime1()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fdevDelayTime1;
    return ret;
}

double MainScreenModel::getDeadZoneTime()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fDeadZoneTime;
    return ret;
}

double MainScreenModel::getTof0()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fTof0;
    return ret;
}

double MainScreenModel::getTof1()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fTof1;
    return ret;
}

double MainScreenModel::getTof0Marker()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fTof0Marker;
    return ret;
}

double MainScreenModel::getTof1Marker()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fTof1Marker;
    return ret;
}

double MainScreenModel::getVelCoeff0()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fVelCoeff0;
    return ret;
}

double MainScreenModel::getVelCoeff1()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    double ret = m_fVelCoeff1;
    return ret;
}

///////////////////////////////////////////////////////
// setter functions
///////////////////////////////////////////////////////
void MainScreenModel::setUseFlag(QList<bool> arr)
{
    DW_UNUSED(arr);
}

void MainScreenModel::setConName(QList<QString> arr)
{
    if (m_lstConName != arr)
    {
        m_lock.lock();
        m_lstConName = arr;
        m_lock.unlock();
        emit conNameChanged();
    }
}

void MainScreenModel::setConValue(QList<double> arr)
{
    if (m_lstConValue != arr)
    {
        m_lock.lock();
        m_lstConValue = arr;
        m_lock.unlock();
        emit conValueChanged();
    }
}

void MainScreenModel::setConUnit(QList<QString> arr)
{
    if (m_lstConUnit != arr)
    {
        m_lock.lock();
        m_lstConUnit = arr;
        m_lock.unlock();
        emit conUnitChanged();
    }
}

void MainScreenModel::setSigName(QList<QString> arr)
{
    if (m_lstSigName != arr)
    {
        m_lock.lock();
        m_lstSigName = arr;
        m_lock.unlock();
        emit conNameChanged();
    }
}

void MainScreenModel::setDateTime(QString val)
{
    if (m_strDateTime != val)
    {
        m_lock.lock();
        m_strDateTime = val;
        m_lock.unlock();
        emit dateTimeChanged();
    }
}

void MainScreenModel::setSbTemp(double val)
{
    if (dutil::compareDouble(m_fSbTemp, val) == false)
    {
        m_lock.lock();
        m_fSbTemp = val;
        m_lock.unlock();
        emit sbTempChanged();
    }
}

void MainScreenModel::setVelocitySound(double val)
{
    if (dutil::compareDouble(m_fVelocitySound, val) == false)
    {
        m_lock.lock();
        m_fVelocitySound = val;
        m_lock.unlock();
        emit velocitySoundChanged();
    }
}

void MainScreenModel::setVelocityGas(double val)
{
    if (dutil::compareDouble(m_fVelocityGas, val) == false)
    {
        m_lock.lock();
        m_fVelocityGas = val;
        m_lock.unlock();
        emit velocityGasChanged();
    }
}

void MainScreenModel::setCalculatedTemp(double val)
{
    if (dutil::compareDouble(m_fCalculatedTemp, val) == false)
    {
        m_lock.lock();
        m_fCalculatedTemp = val;
        m_lock.unlock();
        emit calculatedTempChanged();
    }
}

void MainScreenModel::setRsq0(double val)
{
    if (dutil::compareDouble(m_fRsq0, val) == false)
    {
        m_lock.lock();
        m_fRsq0 = val;
        m_lock.unlock();
        emit rsq0Changed();
    }
}

void MainScreenModel::setRsq1(double val)
{
    if (dutil::compareDouble(m_fRsq1, val) == false)
    {
        m_lock.lock();
        m_fRsq1 = val;
        m_lock.unlock();
        emit rsq1Changed();
    }
}

void MainScreenModel::setAdcDelay(double val)
{
    if (dutil::compareDouble(m_fAdcDelay, val) == false)
    {
        m_lock.lock();
        m_fAdcDelay = val;
        m_lock.unlock();
        emit adcDelayChanged();
    }
}

void MainScreenModel::setDevDelayTime0(double val)
{
    if (dutil::compareDouble(m_fdevDelayTime0, val) == false)
    {
        m_lock.lock();
        m_fdevDelayTime0 = val;
        m_lock.unlock();
        emit devDelayTime0Changed();
    }
}

void MainScreenModel::setDevDelayTime1(double val)
{
    if (dutil::compareDouble(m_fdevDelayTime1, val) == false)
    {
        m_lock.lock();
        m_fdevDelayTime1 = val;
        m_lock.unlock();
        emit devDelayTime1Changed();
    }
}

void MainScreenModel::setDeadZoneTime(double val)
{
    if (dutil::compareDouble(m_fDeadZoneTime, val) == false)
    {
        m_lock.lock();
        m_fDeadZoneTime = val;
        m_lock.unlock();
        emit deadZoneTimeChanged();
    }
}

void MainScreenModel::setTof0(double val)
{
    if (dutil::compareDouble(m_fTof0, val) == false)
    {
        m_lock.lock();
        m_fTof0 = val;
        m_lock.unlock();
        emit tof0Changed();
    }
}

void MainScreenModel::setTof1(double val)
{
    if (dutil::compareDouble(m_fTof1, val) == false)
    {
        m_lock.lock();
        m_fTof1 = val;
        m_lock.unlock();
        emit tof1Changed();
    }
}

void MainScreenModel::setTof0Marker(double val)
{
    if (dutil::compareDouble(m_fTof0Marker, val) == false)
    {
        m_lock.lock();
        m_fTof0Marker = val;
        m_lock.unlock();
        emit tof0MarkerChanged();
    }
}

void MainScreenModel::setTof1Marker(double val)
{
    if (dutil::compareDouble(m_fTof1Marker, val) == false)
    {
        m_lock.lock();
        m_fTof1Marker = val;
        m_lock.unlock();
        emit tof1MarkerChanged();
    }
}

void MainScreenModel::setVelCoeff0(double val)
{
    if (dutil::compareDouble(m_fVelCoeff0, val) == false)
    {
        //CFG_GFM->SetVelCoeff0(val);

        m_lock.lock();
        m_fVelCoeff0 = val;
        m_lock.unlock();
        emit velCoeff0Changed();
    }
}

void MainScreenModel::setVelCoeff1(double val)
{
    if (dutil::compareDouble(m_fVelCoeff1, val) == false)
    {
        //CFG_GFM->SetVelCoeff1(val);

        m_lock.lock();
        m_fVelCoeff1 = val;
        m_lock.unlock();
        emit velCoeff1Changed();
    }
}
