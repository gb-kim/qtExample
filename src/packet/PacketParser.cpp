#include <string.h>
#include <stdlib.h>
#include "PacketParser.h"
#include "PacketType.h"
#include "packet/hart_board/HartCmdRes.h"

PacketBase* PacketParser::FromPacket(char* pData, int32_t nData)
{
    PacketBase*  pPacket = nullptr;
    char         pBuf[3] = {0};
    uint8_t      slaveID;
    uint8_t      cmdType;

    memcpy(pBuf, &pData[1], 2); pBuf[2] = 0;
    slaveID = static_cast<uint8_t>(strtoul(pBuf, nullptr, 16));

    memcpy(pBuf, &pData[3], 2); pBuf[2] = 0;
    cmdType = static_cast<uint8_t>(strtoul(pBuf, nullptr, 16));

    switch (slaveID)
    {
    case dwtype::SLAVE_ID_INTEGRATED_IOB:
    case dwtype::SLAVE_ID_FILTER_WHEEL_MOTOR:
    case dwtype::SLAVE_ID_ACU_WHEEL_MOTOR:
        break;
    case dwtype::SLAVE_ID_HART_CONV_BOARD:
        if (cmdType == dwtype::HART_CMD_RES) pPacket = new HartCmdRes();
        break;
    }

    if ( (pPacket != nullptr) && (pPacket->FromPacket(pData, nData) != 0) )
    {
        delete pPacket;
        return nullptr;
    }

    return pPacket;
}
