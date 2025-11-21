#ifndef PACKETPARSER_H_
#define PACKETPARSER_H_

#include <stdint.h>
#include "PacketBase.h"

class PacketParser
{
public:
    PacketParser() {}
    ~PacketParser() {}

    static PacketBase* FromPacket(char* pData, int32_t nData);
};

#endif // PACKETPARSER_H_
