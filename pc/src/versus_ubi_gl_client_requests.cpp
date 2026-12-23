// versus_ubi_gl_client_requests.cpp -- requests clGLClient hands on to the clients behind it

#include "versus_ubi_gl_client.h"

// clGLClient::SendAccountRequest66: logs on.
bool clGLClient::SendAccountRequest66( const char* Name, const char* Password,
    const char* Version, bool bFlag )
{
    return Clients->SendAccountRequest66( Name, Password, Version, bFlag );
}

// clGLClient::SendLobbyRequest18: joins a room.
bool clGLClient::SendLobbyRequest18( int RoomId, int ServerId, const char* Text,
    bool bFlag, const char* Second, int Number )
{
    return Clients->SendLobbyRequest18( RoomId, ServerId, Text, bFlag, Second, Number );
}

// clGLClient::SendLobbyRequest21
bool clGLClient::SendLobbyRequest21( int RoomId, int ServerId, const void* Block,
    int BlockSize, unsigned short Kind, const char* Text )
{
    return Clients->SendLobbyRequest21( RoomId, ServerId, Block, BlockSize, Kind, Text );
}

// clGLClient::SetLadderGroup
bool clGLClient::SetLadderGroup( const char* Name, bool bFlag )
{
    return Clients->SetLadderGroup( Name, bFlag );
}
