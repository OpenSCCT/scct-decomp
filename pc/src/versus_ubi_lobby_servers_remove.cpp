// versus_ubi_lobby_servers_remove.cpp -- the ubi.com library's removal of one of its lobby servers

#include "versus_ubi_lobby_servers.h"

// SendToAllServers: sends a lobby message to every connected server. Its unit is recorded
// elsewhere; it is repeated here because the compiler treats the first function that destroys a
// list of data differently from those that follow it.
bool CLobbySrvConnectionList::SendToAllServers( int Type, int Priority, clDataList Data )
{
    clDataList Message;

    Message.Add( Type );
    Message.Add( Data );
    return SendToAll( MESSAGE_LOBBY_SERVER, Priority, &Message );
}

// RemoveServer: tells the game that every room of a server has left it, that the server is
// closed if it was closing, and that the last one is gone; its address is dropped.
bool CLobbySrvConnectionList::RemoveServer( int ServerId )
{
    clDataList Values;
    clDataList Message;
    UbiAddressMap::iterator Found;

    Found = Addresses.find( ServerId );
    if ( Found == Addresses.end() ) {
        return false;
    }

    ExtAlloc::list<int>::iterator User;

    for ( User = ( *Found ).second.Users.begin(); User != ( *Found ).second.Users.end(); ++User ) {
        Values.Add( *User );
        Values.Add( ServerId );
        Message.Add( 0x37 );
        Message.Add( Values );
        AddMessage( WaitsForGame, *User, ServerId, MESSAGE_LOBBY_SERVER, 0, Message );
        Values.RemoveAll();
        Message.RemoveAll();
    }
    ( *Found ).second.Users.clear();
    if ( IsClosing( ServerId ) ) {
        Values.Add( ServerId );
        Message.Add( 0x12 );
        Message.Add( Values );
        AddMessage( WaitsForGame, 0, ServerId, MESSAGE_LOBBY_SERVER, 0, Message );
        Disconnect( ServerId );
    }
    Values.RemoveAll();
    Message.RemoveAll();
    Addresses.erase( Found );
    if ( Addresses.size() == 0 ) {
        Values.Add( ServerId );
        Message.Add( 0x2b );
        Message.Add( Values );
        AddMessage( WaitsForGame, 0, 0, MESSAGE_LOBBY_SERVER, 0, Message );
    }
    return true;
}
