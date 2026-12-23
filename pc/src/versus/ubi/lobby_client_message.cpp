// lobby_client_message.cpp -- the next message of the lobby

#include "lobby_client.h"

// LobbyClient::GetMessage
CCurMessage* LobbyClient::GetMessage()
{
    if ( Connection == 0 ) {
        return 0;
    }
    return Connection->GetMessage();
}
