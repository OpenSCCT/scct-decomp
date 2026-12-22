// versus_srp_endpoint_receive.cpp -- reading the shared socket of the ubi.com reliable protocol

#include "versus_srp_endpoint.h"

enum {
    MaxReceived = 1000,
    HeaderSize = 8
};

// FAKEMATCH: SrpEndpoint::SrpEndpoint. The original file constructs a map with a virtual base
// before Receive, which changes the frame the compiler gives Receive. The constructor itself
// does not match yet, so this stand-in takes its place.
SrpEndpoint::EndpointMap* MakeEndpointMap()
{
    return new SrpEndpoint::EndpointMap;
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
