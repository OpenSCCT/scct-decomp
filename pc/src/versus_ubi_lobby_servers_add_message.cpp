// versus_ubi_lobby_servers_add_message.cpp -- how the lobby servers keep a message until later
//
// The class comes from the type information of the image; the names of its members are invented.

#include "versus_ubi_lobby_servers.h"

// AddMessage: keeps a copy of a message for the game, for its server, or for both.
void CLobbySrvConnectionList::AddMessage( int Where, int RoomId, int ServerId,
    unsigned char Type, unsigned char Priority, clDataList Data )
{
    PendingMessage* Added = new PendingMessage;
    clDataList* Copy = new clDataList( Data );

    Added->RoomId = RoomId;
    Added->ServerId = ServerId;
    Added->Data = Copy;
    Added->Priority = Priority;
    Added->Type = Type;
    if ( Where & WaitsForGame ) {
        Received.insert( Received.end(), Added );
    }
    if ( Where & WaitsForServer ) {
        Sent.push_back( Added );
    }
}
