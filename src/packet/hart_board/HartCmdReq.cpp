#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "HartCmdReq.h"
#include "util/StrUtil.h"

HartCmdReq::HartCmdReq() :
    PacketBase(dwtype::SLAVE_ID_HART_CONV_BOARD, dwtype::HART_CMD_REQ),
    m_fMA(0.0),
    m_nEquipStatus(0)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        m_fDV[i] = 0.0;
    }
}

HartCmdReq::~HartCmdReq()
{
}

int32_t HartCmdReq::FromPacket(char *pData, int32_t nData)
{
    int32_t   idx = 5;
    int32_t   nRet = 0;
    char      pTmp[10];
    int32_t   val;

    // STX(1) + SlaveID(2) + CmdType(2) + Body(?) + ETX(1) + ChkSum(2) + CR(1)
    int32_t   nPacketLen = 9;
    nPacketLen += 72; // add body len

    if (nData < nPacketLen) return -1;

    nRet = PacketBase::FromPacket(pData, nData);
    if (nRet != 0) return nRet;

    // get analog-out data
    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 8);
    val = static_cast<int32_t>(strtoul(pTmp, nullptr, 16));
    m_fMA = static_cast<double>(val) / 1000.0; idx += 8;

    // get DV
    for (uint8_t i = 0; i < 8; i++)
    {
        memcpy(pTmp, &pData[idx], 8);
        val = static_cast<int32_t>(strtoul(pTmp, nullptr, 16));
        m_fDV[i] = static_cast<double>(val) / 1000.0; idx += 8;
    }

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

bool HartCmdReq::ToPacket(char *pData, int32_t &nData)
{
    int32_t   idx = 5;
    uint32_t  val;
    bool      bRet = false;

    // STX(1) + SlaveID(2) + CmdType(2) + Body(?) + ETX(1) + ChkSum(2) + CR(1)
    int32_t   nPacketLen = 9;
    nPacketLen += 72; // add body len

    if (nData < nPacketLen + 1) return false;

    bRet = PacketBase::ToPacket(pData, nData);
    if (bRet == false) return false;

    // set analog-out data
    val = static_cast<uint32_t>(m_fMA * 1000.0);
    sprintf(&pData[idx], "%08X", val); idx += 8;

    // set DV
    for (uint8_t i = 0; i < 8; i++)
    {
        val = static_cast<uint32_t>(m_fDV[i] * 1000.0);
        sprintf(&pData[idx], "%08X", val); idx += 8;
    }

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

void HartCmdReq::SetDV(uint8_t slot, double val)
{
    if (slot >= 8) return;
    m_fDV[slot] = val;
}
double HartCmdReq::GetDV(uint8_t slot)
{
    if (slot >= 8) return 0;
    return m_fDV[slot];
}
