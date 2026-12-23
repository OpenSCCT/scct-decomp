// versus_ubi_lobby_servers_send.cpp -- how the ubi.com library sends a room's message to its server

#include <string.h>

#include "versus_ubi_server_find_stl.h"

#include "versus_ubi_lobby_servers.h"

// The constructor and HasServer have units recorded elsewhere. They are repeated here because the
// compiler's choice of what to expand in Send depends on the functions that come before it.
CLobbySrvConnectionList::CLobbySrvConnectionList( CConnection* InRouter )
{
    Router = InRouter;
    bClosing = false;
    memset( UserName, 0, sizeof( UserName ) );
    memset( Password, 0, sizeof( Password ) );
    memset( Version, 0, sizeof( Version ) );
    EmptyTime = 0;
}

// HasServer: whether a server is known.
bool CLobbySrvConnectionList::HasServer( int ServerId )
{
    UbiAddressMap::iterator Found = Addresses.find( ServerId );

    return ( Found != Addresses.end() ) ? true : false;
}

// Send: sends a room's message to its server. Without a connection the message waits while the
// server's address is asked for; for an unknown server the game is answered with a failure.
bool CLobbySrvConnectionList::Send( int RoomId, int ServerId, int Type, int Priority,
    clDataList Data )
{
    clDataList Answer;
    clDataList Message;
    clDataList Values;

    if ( !HasServer( ServerId ) ) {
        RemoveReceived( ServerId );
        Values.Add( 0x13 );
        Values.Add( RoomId );
        Answer.Add( Type );
        Answer.Add( Values );
        Message.Add( MESSAGE_FAILURE );
        Message.Add( Answer );
        AddMessage( WaitsForGame, RoomId, ServerId, MESSAGE_LOBBY_SERVER, Priority, Message );
        return false;
    }

    UbiAddressMap::value_type& Server = *Addresses.find( ServerId );

    if ( FindConnection( ServerId ) == 0 ) {
        if ( Server.second.unk_84 == ServerUnknown ) {
            AskAddress( ServerId );
        }
        Message.Add( Type );
        Message.Add( Data );
        AddMessage( WaitsForServer, RoomId, ServerId, MESSAGE_LOBBY_SERVER, Priority, Message );
    } else {
        if ( Server.second.Users.size() == 0 ) {
            // unk_90: when the server was first found without users.
            Server.second.unk_90 = 0;
        }
        Message.Add( Type );
        Message.Add( Data );
        return CConnectionList::Send( ServerId, MESSAGE_LOBBY_SERVER, Priority, &Message );
    }
    return true;
}
