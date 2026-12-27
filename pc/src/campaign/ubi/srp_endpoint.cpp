// srp_endpoint.cpp -- the shared sockets of the ubi.com reliable protocol
//
// The functions stand in the order of the image. The constructor is in
// ubi/srp_endpoint_construct.cpp.

#include "srp_endpoint.h"

enum {
    MinBufferSize = 0x20,
    MaxBufferSize = 0x1000,
    FirstPort = 0x400,
    LastPort = 0xffff,
    MaxId = 0xfffff,
    MaxConnections = 0x7fff,
    MaxReceived = 1000,
    MaxSent = 1000,
    HeaderSize = 8
};

// SrpEndpoint::Open: finds or creates the socket a new connection uses and gives the
// connection its identifier there. A shared socket is looked up by its port. Otherwise the
// first one that has room is taken.
SrpEndpoint* SrpEndpoint::Open( unsigned int Address, unsigned short* InPort, unsigned short* Id,
    clBasicProtocol* Connection, bool bShared )
{
    SrpEndpoint* Endpoint = 0;

    if ( Endpoints == 0 ) {
        Endpoints = new EndpointMap;
        if ( Endpoints == 0 ) {
            return 0;
        }
    }

    EndpointMap::iterator Position;

    if ( bShared ) {
        Position = Endpoints->find( *InPort );
    } else {
        Position = Endpoints->begin();
        while ( Position != Endpoints->end()
            && Position->second->Connections.size() >= MaxConnections ) {
            ++Position;
        }
    }

    if ( Position == Endpoints->end() ) {
        Endpoint = new SrpEndpoint;
        if ( Endpoint && Endpoint->Bind( Address, InPort, bShared ) && Endpoint->NewId( Id ) ) {
            Endpoint->Connections.insert(
                _STL::pair<const unsigned short, clBasicProtocol*>( *Id, Connection ) );
            Endpoints->insert(
                _STL::pair<const unsigned short, SrpEndpoint*>( *InPort, Endpoint ) );
            Endpoint->Port = *InPort;
            return Endpoint;
        }
    Failed:
        if ( Endpoints->size() == 0 ) {
            delete Endpoints;
            Endpoints = 0;
        }
        if ( Endpoint ) {
            delete Endpoint;
        }
        return 0;
    }

    if ( !Position->second->NewId( Id ) ) {
        goto Failed;
    }
    Position->second->Connections.insert(
        _STL::pair<const unsigned short, clBasicProtocol*>( *Id, Connection ) );
    return Position->second;
}

// SrpEndpoint::NewId: takes a released identifier, or the next unused one.
bool SrpEndpoint::NewId( unsigned short* Id )
{
    if ( FreeIds.size() != 0 ) {
        *Id = FreeIds.front();
        FreeIds.pop();
        return true;
    } else {
        unsigned int Next = Connections.size() + 1;

        if ( Next > MaxId ) {
            return false;
        }
        *Id = (unsigned short)Next;
        return true;
    }
}

// SrpEndpoint::Release: forgets a connection; the last one closes and deletes the socket.
void SrpEndpoint::Release( unsigned short Id )
{
    if ( Connections.size() != Connections.erase( Id ) && Id != 0 ) {
        FreeIds.push( Id );
    }
    if ( Connections.size() == 0 ) {
        Endpoints->erase( Port );
        Socket.Close();
        if ( Endpoints->size() == 0 ) {
            delete Endpoints;
            Endpoints = 0;
        }
        delete this;
    }
}

// SrpEndpoint::~SrpEndpoint
SrpEndpoint::~SrpEndpoint()
{
    UbiRelease( Buffer );
}

// SrpEndpoint::SetBufferSize: grows the receive buffer, up to its limit.
bool SrpEndpoint::SetBufferSize( unsigned short Size )
{
    if ( Size >= BufferSize ) {
        UbiRelease( Buffer );
        if ( Size > MaxBufferSize ) {
            BufferSize = MaxBufferSize;
            Buffer = (unsigned char*)UbiAllocate( MaxBufferSize );
            return false;
        }
        BufferSize = Size;
        Buffer = (unsigned char*)UbiAllocate( Size );
    }
    return true;
}

// SrpEndpoint::Bind: opens the socket on the port asked for, or on the first free one from it.
bool SrpEndpoint::Bind( unsigned int Address, unsigned short* InPort, bool bShared )
{
    if ( Socket.CreateDatagram() && Socket.SetNonBlocking( true ) ) {
        if ( !bShared ) {
            *InPort = *InPort < FirstPort ? FirstPort : *InPort;

            unsigned short Stop = *InPort < FirstPort ? LastPort : *InPort - 1;

            do {
                if ( Socket.Bind( Address, *InPort ) ) {
                    return true;
                }
                *InPort = *InPort == LastPort ? FirstPort : *InPort + 1;
            } while ( *InPort != Stop );
        } else {
            Socket.Bind( INADDR_ANY, *InPort );
        }
    }
    Error = Socket.GetError();
    Socket.Close();
    return false;
}

// SrpEndpoint::Bind: opens the socket on the port asked for and no other.
bool SrpEndpoint::Bind( unsigned int Address, unsigned short InPort )
{
    if ( !Socket.CreateDatagram() ) {
        goto Failed;
    }
    if ( !Socket.SetNonBlocking( true ) ) {
        goto Failed;
    }
    if ( !Socket.Bind( Address, InPort ) ) {
Failed:
        Error = Socket.GetError();
        Socket.Close();
        return false;
    }
    return true;
}

// SrpEndpoint::SendQueued: sends the packets that wait, until the socket takes no more.
void SrpEndpoint::SendQueued()
{
    for ( int Count = 0; Count < MaxSent; ++Count ) {
        if ( Packets.size() == 0 ) {
            break;
        }

        clSegment* Packet = Packets.front();

        if ( Socket.SendTo( (const char*)Packet->Data, Packet->Size, Packet->Address,
                Packet->Port ) != Packet->Size ) {
            break;
        }
        Packets.RemoveFirst();
    }
}

// SrpEndpoint::Send: sends one packet to the address it carries.
bool SrpEndpoint::Send( clSegment* Packet )
{
    if ( Socket.SendTo( (const char*)Packet->Data, Packet->Size, Packet->Address,
            Packet->Port ) != Packet->Size ) {
        Error = Socket.GetError();
        return false;
    }
    return true;
}

// SrpEndpoint::Receive: hands every waiting datagram to the connection it names.
void SrpEndpoint::Receive()
{
    for ( int Received = 0; Received < MaxReceived; ++Received ) {
        unsigned int Address;
        unsigned short FromPort;
        int Size = Socket.ReceiveFrom( (char*)Buffer, BufferSize, &Address, &FromPort,
            false );

        if ( Size <= 0 ) {
            break;
        }
        if ( Size >= HeaderSize ) {
            unsigned short Id = ( (SrpHeader*)Buffer )->ConnectionId;
            ConnectionMap::iterator Position = Connections.find( Id );

            if ( Position != Connections.end() ) {
                clSegment* Packet = new clSegment( Address, FromPort, Buffer, Size );

                Buffer = (unsigned char*)UbiAllocate( BufferSize );
                Position->second->ReceivePacket( Packet );
            }
        }
    }
}

typedef _STL::pair<const unsigned short, SrpEndpoint*> EndpointEntry;

template struct _STL::hashtable_iterator<EndpointEntry, unsigned short,
    _STL::hash<unsigned short>, _STL::select_first<EndpointEntry, unsigned short>,
    _STL::equal_to<unsigned short>, ExtAlloc::Allocator<EndpointEntry> >;
template class _STL::hash_map<unsigned short, SrpEndpoint*>;
