// versus_srp_endpoint.h -- the sockets the ubi.com reliable protocol shares between connections

#ifndef VERSUS_SRP_ENDPOINT_H
#define VERSUS_SRP_ENDPOINT_H

#include "versus_stlport_hashtable.h"
#include "versus_srp_packet.h"
#include "versus_stlport_list.h"

// A UDP socket of the library. The names are descriptive and invented.
class UbiUdpSocket : public virtual ExtAlloc::OverrideAllocOperators {
public:
    UbiUdpSocket();
    ~UbiUdpSocket();
    bool Create();
    bool SetNonBlocking( int bEnable );
    bool Bind( unsigned int Address, unsigned short Port );
    int GetError();
    bool Close();
    int SendTo( const unsigned char* Data, int Size, unsigned int Address, unsigned short Port );
    int ReceiveFrom( unsigned char* Data, int Size, unsigned int* Address, unsigned short* Port,
        bool bPeek );

    int Handle;
    int Error;
    bool bBound;
};

class SrpEndpoint;

template <class T>
class TSrpList : public _STL::list<T>, public virtual ExtAlloc::OverrideAllocOperators {
public:
};

// guess: what every connection of the protocol has: the peer, its packets waiting to be read
// and the endpoint it shares. The names are invented.
class SrpConnection : public virtual ExtAlloc::OverrideAllocOperators {
public:
    SrpConnection();
    virtual ~SrpConnection();
    virtual void ReceivePacket( SrpPacket* Packet );
    bool Close();
    void SetPeerAddress( unsigned int Address );

    unsigned int PeerAddress;
    char PeerText[0x82];
    unsigned short PeerPort;
    unsigned short unk_90;
    unsigned int LocalAddress;
    char LocalText[0x82];
    unsigned short LocalPort;
    unsigned short Id;
    SrpEndpoint* Endpoint;
    TSrpList<SrpPacket*> Received;
    TSrpList<SrpPacket*> unk_12c;
};

template <class T>
class TSrpMap : public _STL::hash_map<unsigned short, T>,
                public virtual ExtAlloc::OverrideAllocOperators {
public:
};

namespace _STL {
    // queue: the first-in, first-out side of a deque.
    template <class T, class C = deque<T> >
    class queue {
    public:
        queue()
            : Items()
        {
        }

        bool empty() const
        {
            return Items.empty();
        }

        size_t size() const
        {
            return Items.size();
        }

        T& front()
        {
            return Items.front();
        }

        void push( const T& Value )
        {
            Items.push_back( Value );
        }

        void pop()
        {
            Items.pop_front();
        }

        C Items;
    };
}

// guess: the same queue with the library's allocator.
template <class T>
class TSrpFifo : public _STL::queue<T>, public virtual ExtAlloc::OverrideAllocOperators {
public:
};

// guess: one local port and the connections that use it. The names are invented.
class SrpEndpoint : public virtual ExtAlloc::OverrideAllocOperators {
public:
    static SrpEndpoint* Open( unsigned int Address, unsigned short* InPort, unsigned short* Id,
        SrpConnection* Connection, bool bShared );

    SrpEndpoint();
    ~SrpEndpoint();
    bool NewId( unsigned short* Id );
    void Release( unsigned short Id );
    bool SetBufferSize( unsigned short Size );
    bool Bind( unsigned int Address, unsigned short* InPort, bool bShared );
    bool Send( SrpPacket* Packet );
    void Receive();

    typedef TSrpMap<SrpEndpoint*> EndpointMap;
    typedef TSrpMap<SrpConnection*> ConnectionMap;

    static EndpointMap* Endpoints;

    unsigned short Port;
    UbiUdpSocket Socket;
    int Error;
    unsigned int BufferSize;
    ConnectionMap Connections;
    TUbiOwnedQueue<SrpPacket> Packets;
    TSrpFifo<unsigned short> FreeIds;
    unsigned char* Buffer;
};

#endif
