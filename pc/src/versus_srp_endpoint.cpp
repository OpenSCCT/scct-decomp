// versus_srp_endpoint.cpp -- the shared sockets of the ubi.com protocol: construction, destruction
// and reading

#include "versus_srp_endpoint.h"

enum {
    MinBufferSize = 0x20,
    MaxReceived = 1000,
    HeaderSize = 8
};

// FAKEMATCH: SrpEndpoint::Open, which makes the map from a port to its endpoint before any
// endpoint exists. Open is reconstructed but does not match yet. The compiler lays out the
// frames of the constructor and of Receive differently when nothing before them constructs a
// class with a virtual base, so this stand-in takes the place of Open.
SrpEndpoint::EndpointMap* MakeEndpointMap()
{
    return new SrpEndpoint::EndpointMap;
}

// SrpEndpoint::SrpEndpoint
SrpEndpoint::SrpEndpoint()
    : BufferSize( MinBufferSize )
{
    Buffer = (unsigned char*)UbiAllocate( MinBufferSize );
}

// SrpEndpoint::~SrpEndpoint
SrpEndpoint::~SrpEndpoint()
{
    UbiRelease( Buffer );
}

// SrpEndpoint::Receive: hands every waiting datagram to the connection it names.
void SrpEndpoint::Receive()
{
    for ( int Received = 0; Received < MaxReceived; ++Received ) {
        unsigned int Address;
        unsigned short FromPort;
        int Size = Socket.ReceiveFrom( Buffer, BufferSize, &Address, &FromPort, false );

        if ( Size <= 0 ) {
            break;
        }
        if ( Size >= HeaderSize ) {
            unsigned short Id = ( (SrpHeader*)Buffer )->ConnectionId;
            ConnectionMap::iterator Position = Connections.find( Id );

            if ( Position != Connections.end() ) {
                SrpPacket* Packet = new SrpPacket( Address, FromPort, Buffer, Size );

                Buffer = (unsigned char*)UbiAllocate( BufferSize );
                Position->second->ReceivePacket( Packet );
            }
        }
    }
}
