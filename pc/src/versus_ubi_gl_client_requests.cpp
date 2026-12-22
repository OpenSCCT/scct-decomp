// versus_ubi_gl_client_requests.cpp -- requests clGLClient hands on to the clients behind it

#include "versus_ubi_gl_client.h"

// FAKEMATCH: the original is a member of UbiClients itself, which versus_ubi_clients.h does not
// declare: logging on with a name and a password.
class UbiClientsWithLogOn : public UbiClients {
public:
    bool SendAccountRequest66( const char* Name, const char* Password, const char* Version,
        bool bFlag );
};

// FAKEMATCH: the original is four members of clGLClient itself, which versus_ubi_gl_client.h does
// not declare.
class clGLClientWithRequests : public clGLClient {
public:
    bool SendAccountRequest66( const char* Name, const char* Password, const char* Version,
        bool bFlag );
    bool SendLobbyRequest18( int ServerId, int RoomId, const char* Text, bool bFlag,
        const char* Second, int Number );
    bool SendLobbyRequest21( int ServerId, int RoomId, const void* Block, int BlockSize,
        unsigned short Kind, const char* Text );
    bool AskLadderGroup( const char* Name, bool bFlag );
};

// clGLClient::SendAccountRequest66: logs on.
bool clGLClientWithRequests::SendAccountRequest66( const char* Name, const char* Password,
    const char* Version, bool bFlag )
{
    return static_cast<UbiClientsWithLogOn*>( static_cast<UbiClients*>( Clients ) )
        ->SendAccountRequest66( Name, Password, Version, bFlag );
}

// clGLClient::SendLobbyRequest18: joins a room.
bool clGLClientWithRequests::SendLobbyRequest18( int ServerId, int RoomId, const char* Text,
    bool bFlag, const char* Second, int Number )
{
    return Clients->SendLobbyRequest18( ServerId, RoomId, Text, bFlag, Second, Number );
}

// clGLClient::SendLobbyRequest21
bool clGLClientWithRequests::SendLobbyRequest21( int ServerId, int RoomId, const void* Block,
    int BlockSize, unsigned short Kind, const char* Text )
{
    return Clients->SendLobbyRequest21( ServerId, RoomId, Block, BlockSize, Kind, Text );
}

// clGLClient::AskLadderGroup
bool clGLClientWithRequests::AskLadderGroup( const char* Name, bool bFlag )
{
    return Clients->AskLadderGroup( Name, bFlag );
}
