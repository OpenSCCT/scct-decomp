// srp_connection.cpp -- the hash tables from an identifier to a connection and from a
// port to its socket, instantiated for the ubi.com reliable protocol

#include "srp_endpoint.h"
#include <stdlib.h>
#include <string.h>

extern "C" int __cdecl _snprintf( char* Buffer, size_t Size, const char* Format, ... );

// clBasicProtocol::clBasicProtocol
clBasicProtocol::clBasicProtocol()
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

// clBasicProtocol::ReceivePacket: queues a packet the endpoint received for this connection.
void clBasicProtocol::ReceivePacket( clSegment* Packet )
{
    Received.push_back( Packet );
}

// clBasicProtocol::Close: drops every packet and gives the identifier back to the endpoint.
bool clBasicProtocol::Close()
{
    ExtAlloc::list<clSegment*>::iterator Position;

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

// clBasicProtocol::SetLocalAddress: reads a dotted address, and keeps it and its text.
void clBasicProtocol::SetLocalAddress( const char* Text )
{
    const char* Number = Text;
    const char* Position = Text;

    LocalAddress = 0;
    for ( int Part = 0; Part != 4; ++Part ) {
        char Digits[4];
        int Length = 0;

        while ( *Position != '.' && *Position != 0 ) {
            ++Position;
            ++Length;
        }
        if ( Length >= 4 ) {
            goto Done;
        }
        memcpy( Digits, Number, Length );
        Digits[Length] = 0;
        LocalAddress <<= 8;
        LocalAddress += atol( Digits );
        ++Position;
        Number = Position;
    }
    LocalAddress = htonl( LocalAddress );
Done:
    strncpy( LocalText, Text, sizeof( LocalText ) - 1 );
}

// clBasicProtocol::SetLocalAddress: keeps the address and its dotted text.
void clBasicProtocol::SetLocalAddress( unsigned int Address )
{
    unsigned long Host;
    const unsigned char* Bytes = (const unsigned char*)&Host;

    LocalAddress = Address;
    Host = ntohl( Address );
    _snprintf( LocalText, 16, "%d.%d.%d.%d", Bytes[3], Bytes[2], Bytes[1], Bytes[0] );
}

// clBasicProtocol::SetPeerAddress: keeps the address and its dotted text.
void clBasicProtocol::SetPeerAddress( unsigned int Address )
{
    unsigned long Host;
    const unsigned char* Bytes = (const unsigned char*)&Host;

    PeerAddress = Address;
    Host = ntohl( Address );
    _snprintf( PeerText, 16, "%d.%d.%d.%d", Bytes[3], Bytes[2], Bytes[1], Bytes[0] );
}

// clBasicProtocol::~clBasicProtocol
clBasicProtocol::~clBasicProtocol()
{
    Close();
}

template class _STL::vector<void*,
    ExtAlloc::Allocator<_STL::pair<const unsigned short, clBasicProtocol*> > >;
template class _STL::hashtable<_STL::pair<const unsigned short, clBasicProtocol*>, unsigned short,
    _STL::hash<unsigned short>,
    _STL::select_first<_STL::pair<const unsigned short, clBasicProtocol*>, unsigned short>,
    _STL::equal_to<unsigned short>,
    ExtAlloc::Allocator<_STL::pair<const unsigned short, clBasicProtocol*> > >;
template class _STL::hashtable<_STL::pair<const unsigned short, SrpEndpoint*>, unsigned short,
    _STL::hash<unsigned short>,
    _STL::select_first<_STL::pair<const unsigned short, SrpEndpoint*>, unsigned short>,
    _STL::equal_to<unsigned short>,
    ExtAlloc::Allocator<_STL::pair<const unsigned short, SrpEndpoint*> > >;
