// versus_srp_endpoint_open.cpp -- finding or making the socket of a new ubi.com connection

#include "versus_srp_endpoint.h"

enum {
    MaxConnections = 0x7fff
};

// SrpEndpoint::Open: finds or creates the socket a new connection uses and gives the
// connection its identifier there. A shared socket is looked up by its port. Otherwise the
// first one that has room is taken.
SrpEndpoint* SrpEndpoint::Open( unsigned int Address, unsigned short* InPort, unsigned short* Id,
    SrpConnection* Connection, bool bShared )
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
                _STL::pair<const unsigned short, SrpConnection*>( *Id, Connection ) );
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
        _STL::pair<const unsigned short, SrpConnection*>( *Id, Connection ) );
    return Position->second;
}
