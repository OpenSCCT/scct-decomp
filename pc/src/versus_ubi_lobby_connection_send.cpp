// versus_ubi_lobby_connection_send.cpp -- how the ubi.com library sends to its lobby servers
#include "versus_ubi_data.h"

enum { MESSAGE_LOBBY_SERVER = 0xd1 };

// CConnectionList: the connections to several servers. Only what this file uses is declared.
class CConnectionList {
public:
    bool SendToAll( int Type, int Priority, const clDataList* Data );
};

// LobbyConnection: the lobby client's connections to the lobby servers. The name is invented.
class LobbyConnection : public CConnectionList {
public:
    bool SendToServer( int MessageType, int Priority, clDataList Data );
};

// FAKEMATCH: the original is LobbyConnection::AddMessage at 0x258f80, which stands before
// SendToServer in the image. The first function of a file that destroys a clDataList numbers
// its exception states differently. AddMessage itself is in
// versus_ubi_lobby_connection_message.cpp, on headers with which SendToServer does not match.
bool HasData( clDataList Data )
{
    clDataList Message;

    Message.Add( Data );
    return Message.Count() != 0;
}

// LobbyConnection::SendToServer: wraps a message in one of the lobby servers' type and sends it
// to every one of them.
bool LobbyConnection::SendToServer( int MessageType, int Priority, clDataList Data )
{
    clDataList Message;

    Message.Add( MessageType );
    Message.Add( Data );
    return SendToAll( MESSAGE_LOBBY_SERVER, Priority, &Message );
}
