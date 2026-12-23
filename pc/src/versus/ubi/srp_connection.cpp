// srp_connection.cpp -- the hash tables from an identifier to a connection and from a
// port to its socket, instantiated for the ubi.com reliable protocol

#include "srp_endpoint.h"

extern "C" int __cdecl _snprintf( char* Buffer, size_t Size, const char* Format, ... );

// SrpConnection::SrpConnection
SrpConnection::SrpConnection()
    : PeerAddress( 0 )
    , PeerPort( 0 )
    , PeerId( 0 )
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
    ExtAlloc::list<SrpPacket*>::iterator Position;

    for ( Position = Received.begin(); Position != Received.end(); ++Position ) {
        delete *Position;
    }
    for ( Position = Waiting.begin(); Position != Waiting.end(); ++Position ) {
        delete *Position;
    }
    Waiting.clear();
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

// SrpConnection::~SrpConnection
SrpConnection::~SrpConnection()
{
    Close();
}

template class _STL::vector<void*,
    ExtAlloc::Allocator<_STL::pair<const unsigned short, SrpConnection*> > >;
template class _STL::hashtable<_STL::pair<const unsigned short, SrpConnection*>, unsigned short,
    _STL::hash<unsigned short>,
    _STL::select_first<_STL::pair<const unsigned short, SrpConnection*>, unsigned short>,
    _STL::equal_to<unsigned short>,
    ExtAlloc::Allocator<_STL::pair<const unsigned short, SrpConnection*> > >;
template class _STL::hashtable<_STL::pair<const unsigned short, SrpEndpoint*>, unsigned short,
    _STL::hash<unsigned short>,
    _STL::select_first<_STL::pair<const unsigned short, SrpEndpoint*>, unsigned short>,
    _STL::equal_to<unsigned short>,
    ExtAlloc::Allocator<_STL::pair<const unsigned short, SrpEndpoint*> > >;
