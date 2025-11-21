#ifndef HARTCMDREQ_H
#define HARTCMDREQ_H

#include "packet/PacketBase.h"

class HartCmdReq : public PacketBase
{
public:
    HartCmdReq();
    virtual ~HartCmdReq();

    int32_t  FromPacket(char *pData, int32_t nData);
    bool     ToPacket(char *pData, int32_t &nData);

    void     SetMA(double val) { m_fMA = val;  }
    double   GetMA()           { return m_fMA; }

    void     SetDV(uint8_t slot, double val);
    double   GetDV(uint8_t slot);

    void     SetEquipStatus(uint8_t val) { m_nEquipStatus = val;  }
    uint8_t  GetEquipStatus()            { return m_nEquipStatus; }

private:
    double     m_fMA;     // Analog Out (4 ~ 20mA)
    double     m_fDV[8];  // Device Variables slot

    uint8_t    m_nEquipStatus;
};

#endif // HARTCMDREQ_H
