#include "string.h"
#include "GlobalVariable.h"


GlobalVariable* GlobalVariable::m_pInstance = nullptr;

GlobalVariable::GlobalVariable() :
        m_nAppStartTime(0),
        m_bMonitoringQtUI(false),
		m_bWarmupFlag(true),
		m_bCalibrationStatus(false),
        m_fDcpPressure(0.0),
        m_fO2Con(0.0),
        m_bFpgaUpdate(false),
        m_bHartInitFlag(false),
        m_fHartMA(0.0),
        m_fHartEquipStatus(0)
{
    memset(&m_arrAnalogOut, 0x00, sizeof(m_arrAnalogOut));
    memset(&m_arrDigitalOut, 0x00, sizeof(m_arrDigitalOut));
    memset(&m_arrDigitalLoop, 0x00, sizeof(m_arrDigitalLoop));

    memset(&m_fHartDV, 0x00, sizeof(m_fHartDV));
}

GlobalVariable::~GlobalVariable()
{
	if (m_pInstance != nullptr)
	{
		delete m_pInstance;
	}
}

GlobalVariable* GlobalVariable::GetInstance()
{
	if (m_pInstance == nullptr)
	{
		m_pInstance = new GlobalVariable();
	}
	return m_pInstance;
}

/////////////////////////////////////////////////////////////////
// setter / getter
/////////////////////////////////////////////////////////////////
void GlobalVariable::SetAppStartTime(uint32_t nVal)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_nAppStartTime = nVal;
}
uint32_t GlobalVariable::GetAppStartTime()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    uint32_t nVal = m_nAppStartTime;
    return nVal;
}

void GlobalVariable::SetMonitoringQtUI(bool bVal)
{
    m_bMonitoringQtUI = bVal;
}
bool GlobalVariable::GetMonitoringQtUI()
{
    return m_bMonitoringQtUI;
}

void GlobalVariable::SetWarmupFlag(bool bVal)
{
	m_bWarmupFlag = bVal;
}
bool GlobalVariable::GetWarmupFlag()
{
	return m_bWarmupFlag;
}

void GlobalVariable::SetCalibrationStatus(bool bVal)
{
	m_bCalibrationStatus = bVal;
}
bool GlobalVariable::GetCalibrationStatus()
{
	return m_bCalibrationStatus;
}

void GlobalVariable::SetDcpPressure(double fVal)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_fDcpPressure = fVal;
}
double GlobalVariable::GetDcpPressure()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    double fVal = m_fDcpPressure;
	return fVal;
}

void GlobalVariable::SetO2Con(double fVal)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_fO2Con = fVal;
}
double GlobalVariable::GetO2Con()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    double fVal = m_fO2Con;
    return fVal;
}

void GlobalVariable::SetFpgaUpdate(bool bVal)
{
    m_bFpgaUpdate = bVal;
}
bool GlobalVariable::GetFpgaUpdate()
{
    return m_bFpgaUpdate;
}

void GlobalVariable::SetFpgaBinPath(string str)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_strFpgaBinPath = str;
}
string GlobalVariable::GetFpgaBinPath()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    string  str = m_strFpgaBinPath;
    return str;
}

/////////////////////////////////////////////////////////////////
void GlobalVariable::SetAnalogOut(double arr[dwtype::AO_CH_MAX])
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    memcpy(m_arrAnalogOut, arr, sizeof(m_arrAnalogOut));
}
void GlobalVariable::SetAnalogOut(uint8_t ch, double val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    if (ch < dwtype::AO_CH_MAX) m_arrAnalogOut[ch] = val;
}
void GlobalVariable::GetAnalogOut(double arr[dwtype::AO_CH_MAX])
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    memcpy(arr, m_arrAnalogOut, sizeof(m_arrAnalogOut));
}
double GlobalVariable::GetAnalogOut(uint8_t ch)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    double  ret = 0.0;
    if (ch < dwtype::AO_CH_MAX)
    {
        ret = m_arrAnalogOut[ch];
    }
    return ret;
}

void GlobalVariable::SetDigitalOut(bool arr[dwtype::DO_CH_MAX])
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    memcpy(m_arrDigitalOut, arr, sizeof(m_arrDigitalOut));
}
void GlobalVariable::SetDigitalOut(uint8_t ch, bool val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    if (ch < dwtype::DO_CH_MAX) m_arrDigitalOut[ch] = val;
}
void GlobalVariable::GetDigitalOut(bool arr[dwtype::DO_CH_MAX])
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    memcpy(arr, m_arrDigitalOut, sizeof(m_arrDigitalOut));
}
bool GlobalVariable::GetDigitalOut(uint8_t ch)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    bool  ret = false;
    if (ch < dwtype::DO_CH_MAX)
    {
        ret = m_arrDigitalOut[ch];
    }
    return ret;
}

void GlobalVariable::SetDigitalLoop(bool arr[dwtype::DLOOP_CH_MAX])
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    memcpy(m_arrDigitalLoop, arr, sizeof(m_arrDigitalLoop));
}
void GlobalVariable::SetDigitalLoop(uint8_t ch, bool val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    if (ch < dwtype::DLOOP_CH_MAX) m_arrDigitalLoop[ch] = val;
}
void GlobalVariable::GetDigitalLoop(bool arr[dwtype::DLOOP_CH_MAX])
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    memcpy(arr, m_arrDigitalLoop, sizeof(m_arrDigitalLoop));
}
bool GlobalVariable::GetDigitalLoop(uint8_t ch)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    bool  ret = false;
    if (ch < dwtype::DLOOP_CH_MAX)
    {
        ret = m_arrDigitalLoop[ch];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////
void GlobalVariable::SetHartInitFlag(bool bVal)
{
    m_bHartInitFlag = bVal;
}
bool GlobalVariable::GetHartInitFlag()
{
    return m_bHartInitFlag;
}


void GlobalVariable::SetHartMA(double val)
{
    m_fHartMA = val;
}
double GlobalVariable::GetHartMA()
{
    return m_fHartMA;
}

void GlobalVariable::SetHartDV(uint8_t slot, double val)
{
    if (slot >= 8) return;
    m_fHartDV[slot] = val;
}
double GlobalVariable::GetHartDVA(uint8_t slot)
{
    if (slot >= 8) return 0;
    return m_fHartDV[slot];
}

void GlobalVariable::SetHartEquipStatus(uint8_t val)
{
    m_fHartEquipStatus = val;
}
uint8_t GlobalVariable::GetHartEquipStatus()
{
    return m_fHartEquipStatus;
}
