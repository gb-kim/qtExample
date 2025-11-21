#ifndef HARTBOARDINITREQ_H
#define HARTBOARDINITREQ_H

#include "packet/PacketBase.h"

class HartBoardInitReq : public PacketBase
{
    enum
    {
        UNIT_DEGREES_CELSIUS = 32,
        UNIT_METERS_PER_SECOND = 21,
        UNIT_PERCENR = 57,
        UNIT_PPM = 139,
        UNIT_MG_PER_M3 = 170,  // milligrams per cubic meter
    };

public:
    HartBoardInitReq();
    virtual ~HartBoardInitReq();

    int32_t  FromPacket(char *pData, int32_t nData);
    bool     ToPacket(char *pData, int32_t &nData);

    void     SetExpandedDeviceType(uint16_t val)       { m_nExpandedDeviceType = val;  }
    uint16_t GetExpandedDeviceType()                   { return m_nExpandedDeviceType; }

    void     SetHartProtocolMajorRevision(uint8_t val) { m_nHartProtocolMajorRevision = val;  }
    uint8_t  GetHartProtocolMajorRevision()            { return m_nHartProtocolMajorRevision; }

    void     SetManufacturerID(uint16_t val)           { m_nManufacturerID = val;  }
    uint16_t GetManufacturerID()                       { return m_nManufacturerID; }

    void     SetPrivateLabelDistributor(uint16_t val)  { m_nPrivateLabelDistributor = val;  }
    uint16_t GetPrivateLabelDistributor()              { return m_nPrivateLabelDistributor; }

    void     SetDeviceRevision(uint8_t val)            { m_nDeviceRevision = val;  }
    uint8_t  GetDeviceRevision()                       { return m_nDeviceRevision; }

    void     SetSoftwareRevision(uint8_t val)          { m_nSoftwareRevision = val;  }
    uint8_t  GetSoftwareRevision()                     { return m_nSoftwareRevision; }

    void     SetHardwareRevision(uint8_t val)          { m_nHardwareRevision = val;  }
    uint8_t  GetHardwareRevision()                     { return m_nHardwareRevision; }

    void     SetDeviceID(uint32_t val)                 { m_nDeviceID = val;  }
    uint32_t GetDeviceID()                             { return m_nDeviceID; }

    void     SetTag(char *str);
    char*    GetTag();

    void     SetLongTag(char *str);
    char*    GetLongTag();

    void     SetDeviceVariableNum(uint8_t val)         { m_nDeviceVariableNum = val;  }
    uint8_t  GetDeviceVariableNum()                    { return m_nDeviceVariableNum; }

    void     SetUnitCode(uint8_t slot, uint8_t val);
    uint8_t  GetUnitCode(uint8_t slot);

    void     SetDeviceVariableMin(uint8_t slot, int32_t val);
    int32_t  GetDeviceVariableMin(uint8_t slot);

    void     SetDeviceVariableMax(uint8_t slot, int32_t val);
    int32_t  GetDeviceVariableMax(uint8_t slot);

private:
    uint16_t   m_nExpandedDeviceType;
    uint8_t    m_nHartProtocolMajorRevision;
    uint16_t   m_nManufacturerID;
    uint16_t   m_nPrivateLabelDistributor;
    uint8_t    m_nDeviceRevision;
    uint8_t    m_nSoftwareRevision;  // reserved num: 254, 255
    uint8_t    m_nHardwareRevision;  // available value: 0 ~ 30
    uint32_t   m_nDeviceID;
    char       m_szTag[8 + 1];       // format: Packed Ascii
    char       m_szLongTag[32 + 1];  // format: ISO Latin-1

    uint8_t    m_nDeviceVariableNum; // range: 1 ~ 8
    uint8_t    m_arrUnitCode[8];
    int32_t    m_arrDeviceVariableMin[8];
    int32_t    m_arrDeviceVariableMax[8];

    // ???
    uint32_t   m_nFinalAssemblyNum;     // is needed???
    char       m_szDescriptor[16 + 1];  // is needed???

    // ManufacturerID
    // ExpandedDeviceType
    // DeviceID
    // DeviceRevision
    // SoftwareRevision
    // HardwareRevision
        // UniversalCommandRevision
    // PrivateLabelDistributor
    // Tag(8 char string, packed ascii)
    // LongTag(32 char string)

};

#endif // HARTBOARDINITREQ_H
