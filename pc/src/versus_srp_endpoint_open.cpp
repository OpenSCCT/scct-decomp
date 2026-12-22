// versus_srp_endpoint_open.cpp -- making and deleting the shared sockets of the ubi.com protocol

#include "versus_srp_endpoint.h"

enum {
    MinBufferSize = 0x20,
    MaxConnections = 0x7fff
};

// SrpEndpoint::Open: finds or creates the socket a new connection uses and gives the
// connection its identifier there.
SrpEndpoint* SrpEndpoint::Open( unsigned int Address, unsigned short* InPort, unsigned short* Id,
    SrpConnection* Connection, bool bShared )
{
    SrpEndpoint* Endpoint = 0;

    if ( Endpoints == 0 ) {
        Endpoints = new EndpointMap;
        if ( Endpoints == 0 ) {
            return Endpoint;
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
        if ( Endpoint ) {
            if ( Endpoint->Bind( Address, InPort, bShared ) && Endpoint->NewId( Id ) ) {
                Endpoint->Connections.insert(
                    _STL::pair<const unsigned short, SrpConnection*>( *Id, Connection ) );
                Endpoints->insert(
                    _STL::pair<const unsigned short, SrpEndpoint*>( *InPort, Endpoint ) );
                Endpoint->Port = *InPort;
                return Endpoint;
            }
        }
    } else {
        if ( Position->second->NewId( Id ) ) {
            Position->second->Connections.insert(
                _STL::pair<const unsigned short, SrpConnection*>( *Id, Connection ) );
            return Position->second;
        }
    }
    if ( Endpoints->size() == 0 ) {
        delete Endpoints;
        Endpoints = 0;
    }
    if ( Endpoint ) {
        delete Endpoint;
        Endpoint = 0;
    }
    return Endpoint;
}

// SrpEndpoint::SrpEndpoint
SrpEndpoint::SrpEndpoint()
    : BufferSize( MinBufferSize )
{
    Buffer = (unsigned char*)operator new( MinBufferSize );
}

// SrpEndpoint::~SrpEndpoint
SrpEndpoint::~SrpEndpoint()
{
    UbiRelease( Buffer );
}
