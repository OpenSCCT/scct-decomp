// persistent_requests.cpp -- the services client of the ubi.com library: the data kept for players
#include "services.h"

// ServiceClient::TickPersistentData: takes in what the service sent.
bool ServiceClient::TickPersistentData( int Milliseconds )
{
    if ( Proxy != 0 ) {
        return Proxy->Receive( "persistantdata", 0, 0, Milliseconds );
    }
    return false;
}

// ServiceClient::AskPersistentService: asks the router for the service that keeps data for the
// players unless it is already connected.
bool ServiceClient::AskPersistentService()
{
    if ( Proxy == 0 ) {
        return false;
    }

    bool bConnected = Proxy->IsConnected( "persistantdata", 0, 0 );

    if ( !bConnected ) {
        clDataList Data;
        clDataList Message;

        Data.Add( "persistantdata" );
        Data.Add( 0 );
        Data.Add( 0 );
        Message.Add( 1 );
        Message.Add( Data );
        Router->Send( MESSAGE_SERVICE, 1, &Message );
    }
    return true;
}

// ServiceClient::DisconnectPersistent
bool ServiceClient::DisconnectPersistent()
{
    if ( !IsProxyReady() ) {
        return false;
    }
    Proxy->CloseService( "persistantdata", 0, 0 );
    return true;
}
