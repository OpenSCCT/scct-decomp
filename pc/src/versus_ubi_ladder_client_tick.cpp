// versus_ubi_ladder_client_tick.cpp -- the regular work of the client of the ubi.com ladder service

#include "versus_ubi_services.h"

// ServiceClient::TickLadders: sends up to 24 of the requests that wait, or leaves the service two minutes
// after the last one; then handles the service's messages.
bool ServiceClient::TickLadders( int Milliseconds )
{
    if ( LadderState == StateReady ) {
        if ( Waiting.size() != 0 ) {
            clPointerMap<unsigned int, clDataList*>::iterator Current = Waiting.begin();
            int Count = 25;

            while ( Current != Waiting.end() && --Count != 0 ) {
                unsigned int Id = Proxy->Send( "ladderquery", 0, 0, MessageLadderAnswer,
                    ( *Current ).second );
                _STL::pair<unsigned int, unsigned int> Entry =
                    _STL::make_pair( Id, ( *Current ).first );

                Sent.insert(
                    _STL::pair<const unsigned int, unsigned int>( Entry.first, Entry.second ) );
                Waiting.Erase( Current++ );
            }
        } else {
            long Now = time( 0 );

            if ( difftime( Now, LastSendTime ) > 120.0 ) {
                DisconnectLadders();
            }
        }
    }
    if ( Proxy != 0 ) {
        Proxy->Receive( "ladderquery", Milliseconds );
    }
    return true;
}
