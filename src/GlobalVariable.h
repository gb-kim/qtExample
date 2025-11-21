#pragma once

#include <stdint.h>
#include <mutex>
#include <string>
#include "dw_types.h"


#define GVAR        GlobalVariable::GetInstance()

using namespace std;

class GlobalVariable
{
private:
    GlobalVariable();
    ~GlobalVariable();

public:
    static GlobalVariable* GetInstance();

private:
    static GlobalVariable*    m_pInstance;
    std::mutex                m_mutex;

public:
    // setter / getter
    /////////////////////////////////////////////////////////////////
    void     SetAppStartTime(uint32_t nVal);
    uint32_t GetAppStartTime();

    void     SetMonitoringQtUI(bool bVal);
    bool     GetMonitoringQtUI();

    void     SetWarmupFlag(bool bVal);
    bool     GetWarmupFlag();

    void     SetCalibrationStatus(bool bVal);
    bool     GetCalibrationStatus();

    void     SetDcpPressure(double fVal);
    double   GetDcpPressure();

    void     SetO2Con(double fVal);
    double   GetO2Con();

    void     SetFpgaUpdate(bool bVal);
    bool     GetFpgaUpdate();

    void     SetFpgaBinPath(string str);
    string   GetFpgaBinPath();

    /////////////////////////////////////////////////////////////////
    void     SetAnalogOut(double arr[dwtype::AO_CH_MAX]);
    void     SetAnalogOut(uint8_t ch, double val);
    void     GetAnalogOut(double arr[dwtype::AO_CH_MAX]);
    double   GetAnalogOut(uint8_t ch);

    void     SetDigitalOut(bool arr[dwtype::DO_CH_MAX]);
    void     SetDigitalOut(uint8_t ch, bool val);
    void     GetDigitalOut(bool arr[dwtype::DO_CH_MAX]);
    bool     GetDigitalOut(uint8_t ch);

    void     SetDigitalLoop(bool arr[dwtype::DLOOP_CH_MAX]);
    void     SetDigitalLoop(uint8_t ch, bool val);
    void     GetDigitalLoop(bool arr[dwtype::DLOOP_CH_MAX]);
    bool     GetDigitalLoop(uint8_t ch);

    void     SetHartInitFlag(bool bVal);
    bool     GetHartInitFlag();

    void     SetHartMA(double val);
    double   GetHartMA();

    void     SetHartDV(uint8_t slot, double val);
    double   GetHartDVA(uint8_t slot);

    void     SetHartEquipStatus(uint8_t val);
    uint8_t  GetHartEquipStatus();

private:
    uint32_t    m_nAppStartTime;
    bool        m_bMonitoringQtUI;
    bool        m_bWarmupFlag;
    bool        m_bCalibrationStatus;
    double      m_fDcpPressure;
    double      m_fO2Con;

    bool        m_bFpgaUpdate;
    string      m_strFpgaBinPath;

    double      m_arrAnalogOut[dwtype::AO_CH_MAX];
    bool        m_arrDigitalOut[dwtype::DO_CH_MAX];
    bool        m_arrDigitalLoop[dwtype::DLOOP_CH_MAX];

    // HART
    bool        m_bHartInitFlag;
    double      m_fHartMA;
    double      m_fHartDV[8];
    uint8_t     m_fHartEquipStatus;
};
