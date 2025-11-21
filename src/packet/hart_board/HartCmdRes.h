#ifndef HARTCMDRES_H
#define HARTCMDRES_H

#include "packet/PacketBase.h"

class HartCmdRes : public PacketBase
{
public:
    HartCmdRes();
    virtual ~HartCmdRes();

    int32_t  FromPacket(char *pData, int32_t nData);
    bool     ToPacket(char *pData, int32_t &nData);

    void     SetStatus(uint8_t status)     { m_nStatus = status;     }
    uint8_t  GetStatus()                   { return m_nStatus;       }

    void     SetErrorCode(uint8_t errCode) { m_nErrorCode = errCode; }
    uint8_t  GetErrorCode()                { return m_nErrorCode;    }

    void     SetResetFlag(uint8_t errCode) { m_nResetFlag = errCode; }
    uint8_t  GetResetFlag()                { return m_nResetFlag;    }

private:
    uint8_t    m_nStatus;
    uint8_t    m_nErrorCode;
    uint8_t    m_nResetFlag;
};

#endif // HARTCMDRES_H
