// versus_ubi_lobby_client_message.cpp -- the next message of the lobby

#include "versus_ubi_lobby_client.h"

// FAKEMATCH: the original is a member of LobbyConnection itself, which versus_ubi_lobby_client.h
// does not declare.
class LobbyConnectionWithMessages : public LobbyConnection {
public:
    CCurMessage* GetMessage();
};

// LobbyClient::GetMessage
CCurMessage* LobbyClient::GetMessage()
{
    if ( Connection == 0 ) {
        return 0;
    }
    return static_cast<LobbyConnectionWithMessages*>( Connection )->GetMessage();
}
