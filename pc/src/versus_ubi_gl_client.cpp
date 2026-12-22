// versus_ubi_gl_client.cpp -- clGLClient, the front object of the ubi.com library
//
// clGLClient is named by the type information of the image, its members are not: see the header.

#include "versus_ubi_gl_client.h"

// clGLClient::clGLClient: makes the clients and hears from all of them.
clGLClient::clGLClient()
{
    if ( !bClientExists ) {
        bClientExists = true;
    }
    Clients = static_cast<UbiClientsWithSetters*>( new UbiClients );
    Clients->SetLoginCallbacks( this );
    Clients->SetFriendsCallbacks( this );
    Clients->SetLobbyCallbacks( this );
    Clients->SetPersistentCallbacks( this );
    Clients->SetLadderCallbacks( this );
}

// clGLClient::~clGLClient
clGLClient::~clGLClient()
{
    if ( bClientExists ) {
        bClientExists = false;
    }
    if ( Clients != 0 ) {
        delete Clients;
    }
}

// clGLClient::OpenRouter: connects to the router.
bool clGLClient::OpenRouter( const char* Address, unsigned short Port )
{
    return Clients->OpenRouter( Address, Port );
}

// clGLClient::SendQueryRequest4f: asks about another player.
int clGLClient::SendQueryRequest4f( const char* Name )
{
    if ( Clients == 0 ) {
        return ErrorNotOpen;
    }
    return Clients->SendQueryRequest4f( Name );
}

// clGLClient::SendQueryRequest50: asks about another player.
int clGLClient::SendQueryRequest50( const char* Name )
{
    if ( Clients == 0 ) {
        return ErrorNotOpen;
    }
    return Clients->SendQueryRequest50( Name );
}

// clGLClient::SendQueryRequest54: sends that request.
int clGLClient::SendQueryRequest54()
{
    if ( Clients == 0 ) {
        return ErrorNotOpen;
    }
    return Clients->SendQueryRequest54();
}

// clGLClient::OpenLobby: logs on to the lobby.
bool clGLClient::OpenLobby( const char* Name, signed char Flag, unsigned short LocalPort )
{
    return Clients->OpenLobby( Name, Flag, LocalPort );
}

// clGLClient::SendLobbyRequest0c: asks the lobby for a new room.
bool clGLClient::SendLobbyRequest0c( int ServerId, int RoomId, const char* Name,
    const char* Password, unsigned short Kind, unsigned short First, unsigned short Second,
    const char* Block, int BlockSize, const char* SecondBlock, int SecondBlockSize,
    const char* Third, const char* Fourth, const char* Fifth )
{
    return Clients->SendLobbyRequest0c( ServerId, RoomId, Name, Password, Kind, First, Second,
        Block, BlockSize, SecondBlock, SecondBlockSize, Third, Fourth, Fifth );
}

// clGLClient::SendLobbyRequest1f: changes the settings of a room.
bool clGLClient::SendLobbyRequest1f( int ServerId, int RoomId, signed char unk_a2,
    signed char unk_a3, signed char unk_a4, int unk_a5, int unk_a6, const char* Text,
    const void* Block, int BlockSize, const void* SecondBlock, int SecondBlockSize )
{
    return Clients->SendLobbyRequest1f( ServerId, RoomId, unk_a2, unk_a3, unk_a4, unk_a5,
        unk_a6, Text, Block, BlockSize, SecondBlock, SecondBlockSize );
}

// clGLClient::AskPlayers: asks for the standings of players.
bool clGLClient::AskPlayers( const char** Names, unsigned Count )
{
    return Clients->AskPlayers( Names, Count, false );
}

// clGLClient::AskPlayersInfo: asks for the ladder data of players.
bool clGLClient::AskPlayersInfo( const char** Names, unsigned Count )
{
    return Clients->AskPlayers( Names, Count, true );
}
