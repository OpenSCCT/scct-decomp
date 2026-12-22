// versus_ubi_ladder_ask_service.cpp -- the ubi.com ladder client's request for the ladder service
//
// The unwind section of AskService is recorded from this file. AskService has a record from
// versus_ubi_ladder_client.cpp too, without the named answer of IsConnected that only the unwind
// code's stack slots show.

#include "versus_ubi_ladder_client.h"

// LadderClient::AskService: asks the router for the ladder service unless it is already connected.
bool LadderClient::AskService()
{
    if ( Proxy == 0 ) {
        return false;
    }

    bool bConnected = Proxy->IsConnected( "ladderquery", 0, 0 );

    if ( !bConnected ) {
        clDataList Data;
        clDataList Message;

        Data.Add( "ladderquery" );
        Data.Add( 0 );
        Data.Add( 0 );
        Message.Add( 1 );
        Message.Add( Data );
        Router->Send( 0xcc, 1, Message );
    }
    return true;
}
