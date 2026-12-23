// versus_srp_endpoint_construct.cpp -- the constructor of a socket of the ubi.com reliable
// protocol, through a stand-in for its class
//
// SrpEndpoint::SrpEndpoint(), written with the classes of versus_srp_endpoint.h, has every
// instruction of the function at 0x2c13e0. One of them stands in another place: "push eax" comes
// before "lea ecx, [edi + 4]" at 0x2c1452. The order is right only without the declared
// constructor of ExtAlloc::OverrideAllocOperators, and other functions of the library show that
// constructor. The source that explains both is not found.

#include "versus_srp_endpoint.h"

enum {
    MinBufferSize = 0x20
};

// FAKEMATCH: ExtAlloc::OverrideAllocOperators, here without its declared constructors.
class SrpStandInOperators {
public:
    static void* __stdcall operator new( unsigned int Size )
    {
        return UbiAllocate( Size );
    }

    static void __stdcall operator delete( void* Memory )
    {
        UbiRelease( Memory );
    }

protected:
    ~SrpStandInOperators()
    {
    }
};

// FAKEMATCH: TSrpMap<SrpConnection*>.
class SrpStandInMap : public _STL::hash_map<unsigned short, SrpConnection*>,
                      public virtual SrpStandInOperators {
public:
};

// FAKEMATCH: ExtAlloc::deque<SrpPacket*>.
class SrpStandInQueue : public _STL::deque<SrpPacket*, ExtAlloc::Allocator<SrpPacket*> >,
                        public virtual SrpStandInOperators {
public:
};

// FAKEMATCH: TUbiOwnedQueue<SrpPacket>.
class SrpStandInOwnedQueue : public SrpStandInQueue {
public:
    virtual ~SrpStandInOwnedQueue();
};

// FAKEMATCH: TSrpFifo<unsigned short>.
class SrpStandInFifo : public _STL::queue<unsigned short>, public virtual SrpStandInOperators {
public:
};

// FAKEMATCH: SrpEndpoint.
class SrpStandInEndpoint : public virtual SrpStandInOperators {
public:
    SrpStandInEndpoint();
    ~SrpStandInEndpoint();

    unsigned short Port;
    UbiSocket Socket;
    int Error;
    unsigned int BufferSize;
    SrpStandInMap Connections;
    SrpStandInOwnedQueue Packets;
    SrpStandInFifo FreeIds;
    unsigned char* Buffer;
};

// FAKEMATCH: the functions in front of the constructor in versus_srp_endpoint.cpp, from which the
// compiler knows what cannot throw.
SrpStandInMap* MakeStandInMap()
{
    return new SrpStandInMap;
}

// FAKEMATCH: SrpEndpoint::SrpEndpoint.
SrpStandInEndpoint::SrpStandInEndpoint()
    : BufferSize( MinBufferSize )
{
    Buffer = (unsigned char*)UbiAllocate( MinBufferSize );
}
