#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "HartBoardInitReq.h"
#include "util/StrUtil.h"

HartBoardInitReq::HartBoardInitReq() :
    PacketBase(dwtype::SLAVE_ID_HART_CONV_BOARD, dwtype::HART_CMD_INIT_REQ)
{
    m_nExpandedDeviceType = 0;
    m_nHartProtocolMajorRevision = 7;
    m_nManufacturerID = 0;
    m_nPrivateLabelDistributor = 0;
    m_nDeviceRevision = 0;
    m_nSoftwareRevision = 0;  // reserved num: 254, 255
    m_nHardwareRevision = 0;  // available value: 0 ~ 30
    m_nDeviceID = 0;
    memset(m_szTag, 0x00, sizeof(m_szTag));
    memset(m_szLongTag, 0x00, sizeof(m_szLongTag));

    m_nDeviceVariableNum = 1;

    for (uint8_t i = 0; i < 8; i++)
    {
        m_arrUnitCode[i] = UNIT_PPM;
        m_arrDeviceVariableMin[i] = 0;
        m_arrDeviceVariableMax[i] = 100;
    }
}

HartBoardInitReq::~HartBoardInitReq()
{
}

int32_t HartBoardInitReq::FromPacket(char *pData, int32_t nData)
{
    int32_t   idx = 5;
    int32_t   nRet = 0;
    char      pTmp[10];

    // STX(1) + SlaveID(2) + CmdType(2) + Body(?) + ETX(1) + ChkSum(2) + CR(1)
    int32_t   nPacketLen = 9;
    nPacketLen += 56; // add body len

    if (nData < nPacketLen) return -1;

    nRet = PacketBase::FromPacket(pData, nData);
    if (nRet != 0) return nRet;

    // parse packet body
    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 4); idx += 4;
    m_nExpandedDeviceType = static_cast<uint16_t>(strtoul(pTmp, nullptr, 16));

    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2); idx += 2;
    m_nHartProtocolMajorRevision = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 4); idx += 4;
    m_nManufacturerID = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 4); idx += 4;
    m_nPrivateLabelDistributor = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2); idx += 2;
    m_nDeviceRevision = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2); idx += 2;
    m_nSoftwareRevision = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2); idx += 2;
    m_nHardwareRevision = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 8); idx += 8;
    m_nDeviceID = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    memcpy(m_szTag, &pData[idx], sizeof(m_szTag)); idx += sizeof(m_szTag);
    memcpy(m_szLongTag, &pData[idx], sizeof(m_szLongTag)); idx += sizeof(m_szLongTag);

    // check ETX
    if (pData[idx] != dwtype::CODE_ETX) return -11;

    // check checksum
    idx++;
    dutil::MakeCheckSum(pData, idx, m_chk1, m_chk2);
    if ( (m_chk1 != pData[idx]) || (m_chk2 != pData[idx + 1]) ) return -12;

    // check CR
    idx += 2;
    if (pData[idx] != dwtype::CODE_CR) return -13;

    return 0;
}

bool HartBoardInitReq::ToPacket(char *pData, int32_t &nData)
{
    int32_t   idx = 5;
    bool      bRet = false;

    // STX(1) + SlaveID(2) + CmdType(2) + Body(?) + ETX(1) + ChkSum(2) + CR(1)
    int32_t   nPacketLen = 9;
    nPacketLen += 56; // add body len

    if (nData < nPacketLen + 1) return false;

    bRet = PacketBase::ToPacket(pData, nData);
    if (bRet == false) return false;

    // set packet body
    sprintf(&pData[idx], "%04X", m_nExpandedDeviceType)        ; idx += 4;
    sprintf(&pData[idx], "%02X", m_nHartProtocolMajorRevision) ; idx += 2;
    sprintf(&pData[idx], "%04X", m_nManufacturerID)            ; idx += 4;
    sprintf(&pData[idx], "%04X", m_nPrivateLabelDistributor)   ; idx += 4;
    sprintf(&pData[idx], "%02X", m_nDeviceRevision)            ; idx += 2;
    sprintf(&pData[idx], "%02X", m_nSoftwareRevision)          ; idx += 2;
    sprintf(&pData[idx], "%02X", m_nHardwareRevision)          ; idx += 2;
    sprintf(&pData[idx], "%08X", m_nDeviceID)                  ; idx += 8;

    memcpy(&pData[idx], m_szTag, sizeof(m_szTag)); idx += sizeof(m_szTag);
    memcpy(&pData[idx], m_szLongTag, sizeof(m_szLongTag)); idx += sizeof(m_szLongTag);

    // set data(ETX / checksum / CR)
    pData[idx] = dwtype::CODE_ETX; idx++;
    dutil::MakeCheckSum(pData, idx, m_chk1, m_chk2);

    pData[idx] = m_chk1 ; idx++;
    pData[idx] = m_chk2 ; idx++;
    pData[idx] = dwtype::CODE_CR; idx++;
    pData[idx] = 0; // to make null terminated string

    nData = idx;
    return true;
}

void HartBoardInitReq::SetTag(char *str)
{
    if (str == nullptr) return;
    if (strlen(str) < sizeof(m_szTag)) strcpy(m_szTag, str);
}
char* HartBoardInitReq::GetTag()
{
    return m_szTag;
}

void HartBoardInitReq::SetLongTag(char *str)
{
    if (str == nullptr) return;
    if (strlen(str) < sizeof(m_szLongTag)) strcpy(m_szLongTag, str);
}
char* HartBoardInitReq::GetLongTag()
{
    return m_szLongTag;
}

void HartBoardInitReq::SetUnitCode(uint8_t slot, uint8_t val)
{
    if (slot >= 8) return;
    m_arrUnitCode[slot] = val;
}
uint8_t HartBoardInitReq::GetUnitCode(uint8_t slot)
{
    if (slot >= 8) return 0;
    return m_arrUnitCode[slot];
}

void HartBoardInitReq::SetDeviceVariableMin(uint8_t slot, int32_t val)
{
    if (slot >= 8) return;
    m_arrDeviceVariableMin[slot] = val;
}
int32_t HartBoardInitReq::GetDeviceVariableMin(uint8_t slot)
{
    if (slot >= 8) return 0;
    return m_arrDeviceVariableMin[slot];
}

void HartBoardInitReq::SetDeviceVariableMax(uint8_t slot, int32_t val)
{
    if (slot >= 8) return;
    m_arrDeviceVariableMax[slot] = val;
}
int32_t HartBoardInitReq::GetDeviceVariableMax(uint8_t slot)
{
    if (slot >= 8) return 0;
    return m_arrDeviceVariableMax[slot];
}
