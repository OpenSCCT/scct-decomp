// versus_srp_packet.h -- the packets of the ubi.com reliable protocol

#ifndef VERSUS_SRP_PACKET_H
#define VERSUS_SRP_PACKET_H

#include "versus_srp_owned_queue.h"

// guess: the fields before a packet's data, from the values the protocol stores in them.
struct SrpHeader {
    unsigned short Checksum;
    unsigned short ConnectionId;
    unsigned short Length;
    unsigned short Flags;
    unsigned short Sequence;
};

// guess: a datagram with the peer's address. The class and member names are invented.
class SrpPacket : public virtual ExtAlloc::OverrideAllocOperators {
public:
    SrpPacket( unsigned int InAddress, unsigned short InPort, unsigned char* InData,
        unsigned int InSize )
        : Address( InAddress )
        , Port( InPort )
        , Data( InData )
        , Size( InSize )
        , Header( (SrpHeader*)InData )
    {
    }

    virtual ~SrpPacket()
    {
        UbiRelease( Data );
    }

    unsigned int Address;
    unsigned short Port;
    unsigned char* Data;
    int Size;
    SrpHeader* Header;
};

#endif
