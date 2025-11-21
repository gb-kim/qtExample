#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "HartCmdRes.h"
#include "util/StrUtil.h"

HartCmdRes::HartCmdRes() :
	PacketBase(dwtype::SLAVE_ID_HART_CONV_BOARD, dwtype::HART_CMD_RES),
    m_nStatus(0),
    m_nErrorCode(0),
    m_nResetFlag(0)
{
}

HartCmdRes::~HartCmdRes()
{
}

int32_t HartCmdRes::FromPacket(char *pData, int32_t nData)
{
    int32_t  idx = 5;
    int32_t  nRet = 0;
    char     pTmp[10];

    if (nData < 15) return -1;

    nRet = PacketBase::FromPacket(pData, nData);
    if (nRet != 0) return nRet;

    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2);
    m_nStatus = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    idx += 2;
    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2);
    m_nErrorCode = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    idx += 2;
    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2);
    m_nResetFlag = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    idx += 2;
    if (pData[idx] != dwtype::CODE_ETX) return -11;

    idx++;
    dutil::MakeCheckSum(pData, idx, m_chk1, m_chk2);
    if ( (m_chk1 != pData[idx]) || (m_chk2 != pData[idx + 1]) ) return -12;

    idx += 2;
    if (pData[idx] != dwtype::CODE_CR) return -13;

    return 0;
}

bool HartCmdRes::ToPacket(char *pData, int32_t &nData)
{
    int32_t  idx = 5;
    bool     bRet = false;

    if (nData < 15 + 1) return false;

    bRet = PacketBase::ToPacket(pData, nData);
    if (bRet == false) return false;

    sprintf(&pData[idx], "%02X", m_nStatus   ); idx += 2;
    sprintf(&pData[idx], "%02X", m_nErrorCode); idx += 2;
    sprintf(&pData[idx], "%02X", m_nResetFlag); idx += 2;

    pData[idx] = dwtype::CODE_ETX; idx++;
    dutil::MakeCheckSum(pData, idx, m_chk1, m_chk2);

    pData[idx] = m_chk1 ; idx++;
    pData[idx] = m_chk2 ; idx++;
    pData[idx] = dwtype::CODE_CR; idx++;
    pData[idx] = 0; // to make null terminated string

    nData = idx;
    return true;
}
