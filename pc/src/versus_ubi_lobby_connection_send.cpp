// versus_ubi_lobby_connection_send.cpp -- how the ubi.com library sends to its lobby servers
#include "versus_ubi_connection.h"
#include "versus_ubi_lobby_servers.h"

// FAKEMATCH: the original is CLobbySrvConnectionList::AddMessage at 0x258f80, which stands before
// SendToAllServers in the image. The first function of a file that destroys a clDataList numbers
// its exception states differently. AddMessage is recorded
// from another file, on headers with which SendToAllServers does not match.
bool HasData( clDataList Data )
{
    clDataList Message;

    Message.Add( Data );
    return Message.Count() != 0;
}

// CLobbySrvConnectionList::SendToAllServers: wraps a message in one of the lobby servers' type and sends it
// to every one of them.
bool CLobbySrvConnectionList::SendToAllServers( int Type, int Priority, clDataList Data )
{
    clDataList Message;

    Message.Add( Type );
    Message.Add( Data );
    return SendToAll( MESSAGE_LOBBY_SERVER, Priority, &Message );
}
