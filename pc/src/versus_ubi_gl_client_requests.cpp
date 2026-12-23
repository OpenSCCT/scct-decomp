// versus_ubi_gl_client_requests.cpp -- requests clGLClient hands on to the clients behind it

#include "versus_ubi_gl_client.h"

// clGLClient::TickAccounts
bool clGLClient::TickAccounts( unsigned int Limit, unsigned int DispatchLimit )
{
    return Clients->TickAccounts( Limit, DispatchLimit );
}

// clGLClient::CloseRouter
bool clGLClient::CloseRouter()
{
    return Clients->CloseRouter();
}

// clGLClient::SendAccountRequest66: logs on.
bool clGLClient::SendAccountRequest66( const char* Name, const char* Password,
    const char* Version, bool bFlag )
{
    return Clients->SendAccountRequest66( Name, Password, Version, bFlag );
}

// clGLClient::SendAccountRequest4d: the game logs an account off with it.
bool clGLClient::SendAccountRequest4d( const char* Name )
{
    return Clients->SendAccountRequest4d( Name );
}

// clGLClient::SendAccountRequest5d: the game sends it when the connection is answered.
bool clGLClient::SendAccountRequest5d()
{
    return Clients->SendAccountRequest5d();
}

// clGLClient::SendAccountRequest13: the game asks about its account with it.
bool clGLClient::SendAccountRequest13( const char* Text )
{
    return Clients->SendAccountRequest13( Text );
}

// clGLClient::SendAccountRequest62: the game changes the password of an account with it.
bool clGLClient::SendAccountRequest62( const char* First, const char* Second, const char* Third,
    const char* Fourth, const char* Fifth )
{
    return Clients->SendAccountRequest62( First, Second, Third, Fourth, Fifth );
}

// clGLClient::SendAccountRequest01: the game makes an account with it.
bool clGLClient::SendAccountRequest01( const char* First, const char* Second, const char* Third,
    const char* Fourth, const char* Fifth, const char* Sixth, const char* Seventh )
{
    return Clients->SendAccountRequest01( First, Second, Third, Fourth, Fifth, Sixth, Seventh );
}

// clGLClient::SendAccountRequestde: tells the service the language of the player.
bool clGLClient::SendAccountRequestde( const char* Text )
{
    return Clients->SendAccountRequestde( Text );
}

// clGLClient::TickQueries
bool clGLClient::TickQueries( unsigned int Limit, unsigned int DispatchLimit )
{
    return Clients->TickQueries( Limit, DispatchLimit );
}

// clGLClient::SendQueryRequest5c
bool clGLClient::SendQueryRequest5c()
{
    return Clients->SendQueryRequest5c();
}

// clGLClient::OpenQueries
bool clGLClient::OpenQueries( const char* Name, int Flag )
{
    return Clients->OpenQueries( Name, Flag );
}

// clGLClient::SendQueryRequest4b: the game adds a friend with it.
bool clGLClient::SendQueryRequest4b( const char* First, const char* Second, int Number )
{
    return Clients->SendQueryRequest4b( First, Second, Number );
}

// clGLClient::SendQueryRequest4c: the game removes a friend with it.
bool clGLClient::SendQueryRequest4c( const char* Text )
{
    return Clients->SendQueryRequest4c( Text );
}

// clGLClient::SendQueryRequest5b: the game invites a friend with it.
bool clGLClient::SendQueryRequest5b( const char* Text, const void* Block, int BlockSize )
{
    return Clients->SendQueryRequest5b( Text, Block, BlockSize );
}

// clGLClient::TickLobby
bool clGLClient::TickLobby( unsigned int Limit, unsigned int DispatchLimit )
{
    return Clients->TickLobby( Limit, DispatchLimit );
}

// clGLClient::CloseLobby
bool clGLClient::CloseLobby()
{
    return Clients->CloseLobby();
}

// clGLClient::ConfirmLobbyServer
bool clGLClient::ConfirmLobbyServer( int ServerId )
{
    return Clients->ConfirmLobbyServer( ServerId );
}

// clGLClient::SendLobbyRequest17: the game joins a lobby with it.
bool clGLClient::SendLobbyRequest17( int RoomId, int ServerId, const char* Text, int Number )
{
    return Clients->SendLobbyRequest17( RoomId, ServerId, Text, Number );
}

// clGLClient::SendLobbyRequest18: joins a room.
bool clGLClient::SendLobbyRequest18( int RoomId, int ServerId, const char* Text,
    bool bFlag, const char* Second, int Number )
{
    return Clients->SendLobbyRequest18( RoomId, ServerId, Text, bFlag, Second, Number );
}

// clGLClient::SendLobbyRequest08: the game leaves a lobby or a room with it.
bool clGLClient::SendLobbyRequest08( int RoomId, int ServerId )
{
    return Clients->SendLobbyRequest08( RoomId, ServerId );
}

// clGLClient::SendLobbyRequest09
bool clGLClient::SendLobbyRequest09( int RoomId, int ServerId, int Number )
{
    return Clients->SendLobbyRequest09( RoomId, ServerId, Number );
}

// clGLClient::SendLobbyRequest11: the game sends it when a match starts.
bool clGLClient::SendLobbyRequest11( int RoomId, int ServerId, int Number )
{
    return Clients->SendLobbyRequest11( RoomId, ServerId, Number );
}

// clGLClient::SendLobbyRequest2d: the game confirms its players with it.
bool clGLClient::SendLobbyRequest2d( int RoomId, int ServerId )
{
    return Clients->SendLobbyRequest2d( RoomId, ServerId );
}

// clGLClient::OpenResults
bool clGLClient::OpenResults( int Id )
{
    return Clients->OpenResults( Id );
}

// clGLClient::SetResult
bool clGLClient::SetResult( const char* Name, int Key, int Value )
{
    return Clients->SetResult( Name, Key, Value );
}

// clGLClient::SendResults
bool clGLClient::SendResults( int RoomId, int ServerId )
{
    return Clients->SendResults( RoomId, ServerId );
}

// clGLClient::CloseResults
bool clGLClient::CloseResults()
{
    return Clients->CloseResults();
}

// clGLClient::SendLobbyRequest2c
bool clGLClient::SendLobbyRequest2c( int RoomId, int ServerId )
{
    return Clients->SendLobbyRequest2c( RoomId, ServerId );
}

// clGLClient::SendLobbyRequest46: the game removes a room it could not use with it.
bool clGLClient::SendLobbyRequest46( int RoomId, int ServerId )
{
    return Clients->SendLobbyRequest46( RoomId, ServerId );
}

// clGLClient::SendLobbyRequest0a: the game removes a player from a room with it.
bool clGLClient::SendLobbyRequest0a( int RoomId, int ServerId, const char* First, const char*
    Second )
{
    return Clients->SendLobbyRequest0a( RoomId, ServerId, First, Second );
}

// clGLClient::SendLobbyRequest21
bool clGLClient::SendLobbyRequest21( int RoomId, int ServerId, const void* Block,
    int BlockSize, unsigned short Kind, const char* Text )
{
    return Clients->SendLobbyRequest21( RoomId, ServerId, Block, BlockSize, Kind, Text );
}

// clGLClient::SendLobbyRequest23
bool clGLClient::SendLobbyRequest23( int RoomId, int ServerId )
{
    return Clients->SendLobbyRequest23( RoomId, ServerId );
}

// clGLClient::SendLobbyRequest22
bool clGLClient::SendLobbyRequest22( int RoomId, int ServerId )
{
    return Clients->SendLobbyRequest22( RoomId, ServerId );
}

// clGLClient::SendLobbyRequest0f
bool clGLClient::SendLobbyRequest0f( int RoomId, int ServerId )
{
    return Clients->SendLobbyRequest0f( RoomId, ServerId );
}

// clGLClient::SendLobbyRequest24: the game bans a player from a room with it.
bool clGLClient::SendLobbyRequest24( int RoomId, int ServerId, const char* First, const char*
    Second )
{
    return Clients->SendLobbyRequest24( RoomId, ServerId, First, Second );
}

// clGLClient::SendLobbyRequest28: the game invites a player with it.
bool clGLClient::SendLobbyRequest28( int RoomId, int ServerId, const char* Text )
{
    return Clients->SendLobbyRequest28( RoomId, ServerId, Text );
}

// clGLClient::SendLobbyRequest2a: the game sends its own addresses with it.
bool clGLClient::SendLobbyRequest2a( const void* Block, int BlockSize )
{
    return Clients->SendLobbyRequest2a( Block, BlockSize );
}

// clGLClient::SendLobbyRequest6a: the game asks in which room a player is.
bool clGLClient::SendLobbyRequest6a( const char* Text )
{
    return Clients->SendLobbyRequest6a( Text );
}

// clGLClient::SendLobbyRequest6d: the game sends its own name with it when it leaves a room.
bool clGLClient::SendLobbyRequest6d( const char* Text )
{
    return Clients->SendLobbyRequest6d( Text );
}

// clGLClient::OpenLadders
bool clGLClient::OpenLadders( const char* Language )
{
    return Clients->OpenLadders( Language );
}

// clGLClient::CloseLadders
bool clGLClient::CloseLadders()
{
    return Clients->CloseLadders();
}

// clGLClient::TickLadders
void clGLClient::TickLadders( unsigned int Limit, unsigned int DispatchLimit )
{
    Clients->TickLadders( Limit, DispatchLimit );
}

// clGLClient::SendLadderRequest
int clGLClient::SendLadderRequest()
{
    return Clients->SendLadderRequest();
}

// clGLClient::AskLadder
bool clGLClient::AskLadder( const char* Name, int In2c, int In30 )
{
    return Clients->AskLadder( Name, In2c, In30 );
}

// clGLClient::AskLadderPlayer
bool clGLClient::AskLadderPlayer( const char* PlayerName, int Count )
{
    return Clients->AskLadderPlayer( PlayerName, Count );
}

// clGLClient::AskLadderRange
bool clGLClient::AskLadderRange( int First, int Count )
{
    return Clients->AskLadderRange( First, Count );
}

// clGLClient::SetLadderGroup
bool clGLClient::SetLadderGroup( const char* Name, bool bFlag )
{
    return Clients->SetLadderGroup( Name, bFlag );
}

// clGLClient::SetLadderFields
bool clGLClient::SetLadderFields( const char** FieldNames, unsigned int Count )
{
    return Clients->SetLadderFields( FieldNames, Count );
}

// clGLClient::GetLadderSize
bool clGLClient::GetLadderSize( unsigned int RequestId, int* Size )
{
    return Clients->GetLadderSize( RequestId, Size );
}

// clGLClient::GetLadderResultCount
bool clGLClient::GetLadderResultCount( unsigned int RequestId, int* Count )
{
    return Clients->GetLadderResultCount( RequestId, Count );
}

// clGLClient::SeekLadderResult
bool clGLClient::SeekLadderResult( unsigned int RequestId, unsigned int Index )
{
    return Clients->SeekLadderResult( RequestId, Index );
}

// clGLClient::NextLadderResult
bool clGLClient::NextLadderResult( unsigned int RequestId )
{
    return Clients->NextLadderResult( RequestId );
}

// clGLClient::GetLadderResultNumber
bool clGLClient::GetLadderResultNumber( unsigned int RequestId, const char* Name, int* Value )
{
    return Clients->GetLadderResultNumber( RequestId, Name, Value );
}

// clGLClient::GetLadderResultText
bool clGLClient::GetLadderResultText( unsigned int RequestId, const char* Name, char* Value )
{
    return Clients->GetLadderResultText( RequestId, Name, Value );
}

// clGLClient::DropLadderResults
void clGLClient::DropLadderResults( unsigned int RequestId )
{
    Clients->DropLadderResults( RequestId );
}

// clGLClient::OpenAlgorithms
int clGLClient::OpenAlgorithms( const char* InName )
{
    return Clients->OpenAlgorithms( InName );
}

// clGLClient::CloseAlgorithms
int clGLClient::CloseAlgorithms()
{
    return Clients->CloseAlgorithms();
}

// clGLClient::TickAlgorithms
int clGLClient::TickAlgorithms( unsigned int Limit, unsigned int DispatchLimit )
{
    return Clients->TickAlgorithms( Limit, DispatchLimit );
}

// clGLClient::CallAlgorithm
int clGLClient::CallAlgorithm( int Function, const AlgorithmValue* Values, int Count,
    AlgorithmCallback Callback, void* UserData, unsigned int* CallId )
{
    return Clients->CallAlgorithm( Function, Values, Count, Callback, UserData, CallId );
}
