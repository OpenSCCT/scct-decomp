// versus_srp_connection.cpp -- the ubi.com reliable protocol's connections and shared sockets

#include "versus_srp_endpoint.h"

extern "C" int __cdecl _snprintf( char* Buffer, size_t Size, const char* Format, ... );
extern "C" __declspec( dllimport ) unsigned long __stdcall ntohl( unsigned long Value );

enum {
    MaxBufferSize = 0x1000,
    FirstPort = 0x400,
    LastPort = 0xffff,
    MaxId = 0xfffff
};

// SrpConnection::SrpConnection
SrpConnection::SrpConnection()
    : PeerAddress( 0 )
    , PeerPort( 0 )
    , unk_90( 0 )
    , LocalAddress( 0 )
    , LocalPort( 0 )
    , Endpoint( 0 )
{
    PeerText[0] = 0;
    LocalText[0] = 0;
}

// SrpConnection::ReceivePacket: queues a packet the endpoint received for this connection.
void SrpConnection::ReceivePacket( SrpPacket* Packet )
{
    Received.push_back( Packet );
}

// SrpConnection::Close: drops every packet and gives the identifier back to the endpoint.
bool SrpConnection::Close()
{
    TSrpList<SrpPacket*>::iterator Position;

    for ( Position = Received.begin(); Position != Received.end(); ++Position ) {
        delete *Position;
    }
    for ( Position = unk_12c.begin(); Position != unk_12c.end(); ++Position ) {
        delete *Position;
    }
    unk_12c.clear();
    Received.clear();
    if ( Endpoint != 0 ) {
        Endpoint->Release( Id );
        Endpoint = 0;
    }
    return true;
}

// SrpConnection::SetPeerAddress: keeps the address and its dotted text.
void SrpConnection::SetPeerAddress( unsigned int Address )
{
    unsigned long Host;
    const unsigned char* Bytes = (const unsigned char*)&Host;

    PeerAddress = Address;
    Host = ntohl( Address );
    _snprintf( PeerText, 16, "%d.%d.%d.%d", Bytes[3], Bytes[2], Bytes[1], Bytes[0] );
}

// SrpEndpoint::NewId: takes a released identifier, or the next unused one.
bool SrpEndpoint::NewId( unsigned short* Id )
{
    if ( FreeIds.size() != 0 ) {
        *Id = FreeIds.front();
        FreeIds.pop_front();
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
        FreeIds.push_back( Id );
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
    if ( Socket.Create() && Socket.SetNonBlocking( 1 ) ) {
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
            Socket.Bind( 0, *InPort );
        }
    }
    Error = Socket.GetError();
    Socket.Close();
    return false;
}

// SrpEndpoint::Send: sends one packet to the address it carries.
bool SrpEndpoint::Send( SrpPacket* Packet )
{
    if ( Socket.SendTo( Packet->Data, Packet->Size, Packet->Address, Packet->Port )
        != Packet->Size ) {
        Error = Socket.GetError();
        return false;
    }
    return true;
}
