// versus_srp_packet.h -- the packets of the ubi.com reliable protocol

#ifndef VERSUS_SRP_PACKET_H
#define VERSUS_SRP_PACKET_H

#include "versus_srp_owned_queue.h"

// guess: the fields before a packet's data, from the values the protocol stores in them.
struct SrpHeader {
    void SetSequence( unsigned short InSequence )
    {
        Sequence = InSequence;
    }

    void SetLength( unsigned short InLength )
    {
        Length = InLength;
    }

    void SetChecksum( unsigned short InChecksum )
    {
        Checksum = InChecksum;
    }

    // Start: names the connection and says what the packet is.
    void Start( unsigned short InConnectionId, unsigned short InFlags )
    {
        ConnectionId = InConnectionId;
        Flags = InFlags;
    }

    // Acknowledge: tells that a packet of the other side has come.
    void Acknowledge( unsigned short InSequence )
    {
        Acknowledged = InSequence;
        Flags |= 4;
    }

    unsigned short Checksum;
    unsigned short ConnectionId;
    unsigned short Length;
    unsigned short Flags;
    unsigned short Sequence;
    unsigned short Acknowledged;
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

    SrpPacket( unsigned int InSize )
        : Size( InSize )
    {
        Data = (unsigned char*)UbiAllocate( InSize );
        Header = (SrpHeader*)Data;
    }

    virtual ~SrpPacket()
    {
        UbiRelease( Data );
    }

    // Checksum: the sum of the packet's words, begun from the seed both sides know.
    unsigned short Checksum( unsigned short Seed )
    {
        unsigned int Sum = 0;
        int Words = Size >> 1;
        const char* Bytes;

        Header->Checksum = Seed;
        if ( Size % 2 ) {
            Sum = *(const char*)Data;
            Bytes = (const char*)Data + 1;
        } else {
            Bytes = (const char*)Data;
        }
        for ( ; Words > 0; --Words ) {
            Sum += *(const unsigned short*)Bytes;
            Bytes += 2;
        }
        Sum = ( Sum >> 16 ) + ( Sum & 0xffff );
        return (unsigned short)~( ( Sum >> 16 ) + Sum );
    }

    // Seal: writes the checksum into the header.
    void Seal( unsigned short Seed )
    {
        Header->Checksum = Checksum( Seed );
    }

    // SetPeer: where the packet goes.
    void SetPeer( unsigned int InAddress, unsigned short InPort, unsigned short ConnectionId,
        unsigned short Flags )
    {
        Address = InAddress;
        Port = InPort;
        Header->Start( ConnectionId, Flags );
    }

    // IsGood: whether the header's checksum is the one the packet should have.
    bool IsGood( unsigned short Seed )
    {
        unsigned short Given = Header->Checksum;
        bool bGood = Given == Checksum( Seed );

        Header->Checksum = Given;
        return bGood;
    }

    unsigned int Address;
    unsigned short Port;
    unsigned char* Data;
    int Size;
    SrpHeader* Header;
};

#endif
