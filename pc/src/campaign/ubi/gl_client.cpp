// gl_client.cpp -- clGLClient, the front object of the ubi.com library
//
// clGLClient is named by the type information of the image, its members are not: see the header.

#include "gl_client.h"

// clGLClient::clGLClient: makes the clients and hears from all of them.
clGLClient::clGLClient()
{
    if ( !bClientExists ) {
        bClientExists = true;
    }
    Clients = new UbiClients;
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

// clGLClient::SendAddIgnoreFriend: asks about another player.
int clGLClient::SendAddIgnoreFriend( const char* Name )
{
    if ( Clients == 0 ) {
        return ErrorNotOpen;
    }
    return Clients->SendAddIgnoreFriend( Name );
}

// clGLClient::SendDelIgnoreFriend: asks about another player.
int clGLClient::SendDelIgnoreFriend( const char* Name )
{
    if ( Clients == 0 ) {
        return ErrorNotOpen;
    }
    return Clients->SendDelIgnoreFriend( Name );
}

// clGLClient::SendIgnoreList: sends that request.
int clGLClient::SendIgnoreList()
{
    if ( Clients == 0 ) {
        return ErrorNotOpen;
    }
    return Clients->SendIgnoreList();
}

// clGLClient::OpenLobby: logs on to the lobby.
bool clGLClient::OpenLobby( const char* Name, signed char Flag, unsigned short LocalPort )
{
    return Clients->OpenLobby( Name, Flag, LocalPort );
}

// clGLClient::SendCreateRoom: asks the lobby for a new room.
bool clGLClient::SendCreateRoom( int GroupId, int ServerId, const char* Name, const char* Game,
    unsigned short Kind, unsigned short MaxPlayers, unsigned short MaxVisitors, const char* Info,
    int InfoSize, const char* SecondBlock, int SecondBlockSize, const char* Password,
    const char* Version, const char* GameVersion )
{
    return Clients->SendCreateRoom( GroupId, ServerId, Name, Game, Kind, MaxPlayers, MaxVisitors,
        Info, InfoSize, SecondBlock, SecondBlockSize, Password, Version, GameVersion );
}

// clGLClient::SendUpdateGroupSettings: changes the settings of a room.
bool clGLClient::SendUpdateGroupSettings( int RoomId, int ServerId, signed char unk_a2,
    signed char unk_a3, signed char unk_a4, int MaxPlayers, int MaxVisitors, const char* Password,
    const void* Info, int InfoSize, const void* SecondBlock, int SecondBlockSize )
{
    return Clients->SendUpdateGroupSettings( RoomId, ServerId, unk_a2, unk_a3, unk_a4, MaxPlayers,
        MaxVisitors, Password, Info, InfoSize, SecondBlock, SecondBlockSize );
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

// clGLClient::SendLogin: logs on.
bool clGLClient::SendLogin( const char* Name, const char* Password, const char* Version,
    bool bFlag )
{
    return Clients->SendLogin( Name, Password, Version, bFlag );
}

// clGLClient::SendLoginWaitModule: the game logs an account off with it.
bool clGLClient::SendLoginWaitModule( const char* Name )
{
    return Clients->SendLoginWaitModule( Name );
}

// clGLClient::SendJoinWaitModule: the game sends it when the connection is answered.
bool clGLClient::SendJoinWaitModule()
{
    return Clients->SendJoinWaitModule();
}

// clGLClient::SendPlayerInfo: the game asks about its account with it.
bool clGLClient::SendPlayerInfo( const char* Name )
{
    return Clients->SendPlayerInfo( Name );
}

// clGLClient::SendModifyUser: the game changes the password of an account with it.
bool clGLClient::SendModifyUser( const char* Password, const char* First, const char* Second,
    const char* Third, const char* Fourth )
{
    return Clients->SendModifyUser( Password, First, Second, Third, Fourth );
}

// clGLClient::SendNewUserRequest: the game makes an account with it.
bool clGLClient::SendNewUserRequest( const char* Version, const char* Name, const char* Password,
    const char* First, const char* Second, const char* Third, const char* Fourth )
{
    return Clients->SendNewUserRequest( Version, Name, Password, First, Second, Third, Fourth );
}

// clGLClient::SendMessageOfTheDay: tells the service the language of the player.
bool clGLClient::SendMessageOfTheDay( const char* Language )
{
    return Clients->SendMessageOfTheDay( Language );
}

// clGLClient::TickQueries
bool clGLClient::TickQueries( unsigned int Limit, unsigned int DispatchLimit )
{
    return Clients->TickQueries( Limit, DispatchLimit );
}

// clGLClient::SendDisconnectFriends
bool clGLClient::SendDisconnectFriends()
{
    return Clients->SendDisconnectFriends();
}

// clGLClient::SendLoginFriends
bool clGLClient::SendLoginFriends( int First, int Second )
{
    return Clients->SendLoginFriends( First, Second );
}

// clGLClient::SendAddFriend: the game adds a friend with it.
bool clGLClient::SendAddFriend( const char* Name, const char* Text, int Number )
{
    return Clients->SendAddFriend( Name, Text, Number );
}

// clGLClient::SendDelFriend: the game removes a friend with it.
bool clGLClient::SendDelFriend( const char* Name )
{
    return Clients->SendDelFriend( Name );
}

// clGLClient::SendPeerPlayer: the game invites a friend with it.
bool clGLClient::SendPeerPlayer( const char* Name, const void* Info, int InfoSize )
{
    return Clients->SendPeerPlayer( Name, Info, InfoSize );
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

// clGLClient::SendJoinLobby: the game joins a lobby with it.
bool clGLClient::SendJoinLobby( int GroupId, int ServerId, const char* Password, int Flags )
{
    return Clients->SendJoinLobby( GroupId, ServerId, Password, Flags );
}

// clGLClient::SendJoinRoom: joins a room.
bool clGLClient::SendJoinRoom( int RoomId, int ServerId, const char* Password, bool bFlag,
    const char* GameVersion, int Flags )
{
    return Clients->SendJoinRoom( RoomId, ServerId, Password, bFlag, GameVersion, Flags );
}

// clGLClient::SendLeaveGroup: the game leaves a lobby or a room with it.
bool clGLClient::SendLeaveGroup( int GroupId, int ServerId )
{
    return Clients->SendLeaveGroup( GroupId, ServerId );
}

// clGLClient::SendGetGroupInfo
bool clGLClient::SendGetGroupInfo( int GroupId, int ServerId, int Number )
{
    return Clients->SendGetGroupInfo( GroupId, ServerId, Number );
}

// clGLClient::SendStartMatch: the game sends it when a match starts.
bool clGLClient::SendStartMatch( int RoomId, int ServerId, unsigned int Number )
{
    return Clients->SendStartMatch( RoomId, ServerId, Number );
}

// clGLClient::SendFinishMatch: the game confirms its players with it.
bool clGLClient::SendFinishMatch( int RoomId, int ServerId )
{
    return Clients->SendFinishMatch( RoomId, ServerId );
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

// clGLClient::SendPlayerMatchStarted
bool clGLClient::SendPlayerMatchStarted( int RoomId, int ServerId )
{
    return Clients->SendPlayerMatchStarted( RoomId, ServerId );
}

// clGLClient::SendPlayerMatchFinished: the game removes a room it could not use with it.
bool clGLClient::SendPlayerMatchFinished( int RoomId, int ServerId )
{
    return Clients->SendPlayerMatchFinished( RoomId, ServerId );
}

// clGLClient::SendKickPlayer: the game removes a player from a room with it.
bool clGLClient::SendKickPlayer( int RoomId, int ServerId, const char* Name, const char* Reason )
{
    return Clients->SendKickPlayer( RoomId, ServerId, Name, Reason );
}

// clGLClient::SendGameReady
bool clGLClient::SendGameReady( int RoomId, int ServerId, const void* Block,
    int BlockSize, unsigned short Kind, const char* Text )
{
    return Clients->SendGameReady( RoomId, ServerId, Block, BlockSize, Kind, Text );
}

// clGLClient::SendGameFinished
bool clGLClient::SendGameFinished( int RoomId, int ServerId )
{
    return Clients->SendGameFinished( RoomId, ServerId );
}

// clGLClient::SendGameConnected
bool clGLClient::SendGameConnected( int RoomId, int ServerId )
{
    return Clients->SendGameConnected( RoomId, ServerId );
}

// clGLClient::SendStartGame
bool clGLClient::SendStartGame( int RoomId, int ServerId )
{
    return Clients->SendStartGame( RoomId, ServerId );
}

// clGLClient::SendBanPlayer: the game bans a player from a room with it.
bool clGLClient::SendBanPlayer( int RoomId, int ServerId, const char* Name, const char* Reason )
{
    return Clients->SendBanPlayer( RoomId, ServerId, Name, Reason );
}

// clGLClient::SendUnbanPlayer: the game invites a player with it.
bool clGLClient::SendUnbanPlayer( int RoomId, int ServerId, const char* Name )
{
    return Clients->SendUnbanPlayer( RoomId, ServerId, Name );
}

// clGLClient::SendChangePlayerInfo: the game sends its own addresses with it.
bool clGLClient::SendChangePlayerInfo( const void* Info, int InfoSize )
{
    return Clients->SendChangePlayerInfo( Info, InfoSize );
}

// clGLClient::SendGetPlayerGroup: the game asks in which room a player is.
bool clGLClient::SendGetPlayerGroup( const char* Name )
{
    return Clients->SendGetPlayerGroup( Name );
}

// clGLClient::SendLobbyRequest6d: the game sends its own name with it when it leaves a room.
bool clGLClient::SendLobbyRequest6d( const char* Game )
{
    return Clients->SendLobbyRequest6d( Game );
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
int clGLClient::CallAlgorithm( unsigned int Function, const AlgorithmValue* Values, int Count,
    AlgorithmCallback Callback, void* UserData, unsigned int* CallId )
{
    return Clients->CallAlgorithm( Function, Values, Count, Callback, UserData, CallId );
}

// clGLClient::SendAccountSleep
bool clGLClient::SendAccountSleep()
{
    return Clients->SendAccountSleep();
}

// clGLClient::SendAccountWakeUp
bool clGLClient::SendAccountWakeUp()
{
    return Clients->SendAccountWakeUp();
}

// clGLClient::SendFriendList
bool clGLClient::SendFriendList()
{
    return Clients->SendFriendList();
}

// clGLClient::SendPagePlayer
bool clGLClient::SendPagePlayer( const char* Name, const char* Text )
{
    return Clients->SendPagePlayer( Name, Text );
}

// clGLClient::SendStatusChange
bool clGLClient::SendStatusChange( int First, int Second )
{
    return Clients->SendStatusChange( First, Second );
}

// clGLClient::SendChangeFriend
bool clGLClient::SendChangeFriend( const char* Name, const char* Text, int Number )
{
    return Clients->SendChangeFriend( Name, Text, Number );
}

// clGLClient::SendSearchPlayer
bool clGLClient::SendSearchPlayer( const char* Name, const char* First, const char* Second,
    const char* Third, const char* Fourth, int SearchKind, const char* Language )
{
    return Clients->SendSearchPlayer( Name, First, Second, Third, Fourth, SearchKind, Language );
}

// clGLClient::SendFriendsRequest98
bool clGLClient::SendFriendsRequest98( const char* Name )
{
    return Clients->SendFriendsRequest98( Name );
}

// clGLClient::SendNewMaster
bool clGLClient::SendNewMaster( int RoomId, int ServerId, const char* Name )
{
    return Clients->SendNewMaster( RoomId, ServerId, Name );
}

// clGLClient::SendGetParentGroupId
bool clGLClient::SendGetParentGroupId( int GroupId, int ServerId )
{
    return Clients->SendGetParentGroupId( GroupId, ServerId );
}

// clGLClient::SendLobbyRequest2e
bool clGLClient::SendLobbyRequest2e( int RoomId, int ServerId )
{
    return Clients->SendLobbyRequest2e( RoomId, ServerId );
}

// clGLClient::SendUpdateGameInfo
bool clGLClient::SendUpdateGameInfo( int RoomId, int ServerId, const char* Info, int InfoSize,
    unsigned short Kind, const char* Text )
{
    return Clients->SendUpdateGameInfo( RoomId, ServerId, Info, InfoSize, Kind, Text );
}

// clGLClient::SendLobbyRequest25
bool clGLClient::SendLobbyRequest25( int RoomId, int ServerId )
{
    return Clients->SendLobbyRequest25( RoomId, ServerId );
}

// clGLClient::AskLadderPlaces
bool clGLClient::AskLadderPlaces( int First, int Count )
{
    return Clients->AskLadderPlaces( First, Count );
}

// clGLClient::SetLadderConditions
bool clGLClient::SetLadderConditions( const CLadderCondition** Conditions, unsigned int Count )
{
    return Clients->SetLadderConditions( Conditions, Count );
}

// clGLClient::GetLadderProperty
bool clGLClient::GetLadderProperty( unsigned int RequestId, const char* Name, char* Value )
{
    return Clients->GetLadderProperty( RequestId, Name, Value );
}

// clGLClient::OpenPersistentData
bool clGLClient::OpenPersistentData()
{
    return Clients->OpenPersistentData();
}

// clGLClient::ClosePersistentData
bool clGLClient::ClosePersistentData()
{
    return Clients->ClosePersistentData();
}

// clGLClient::TickPersistentData
bool clGLClient::TickPersistentData( unsigned int Limit, unsigned int DispatchLimit )
{
    return Clients->TickPersistentData( Limit, DispatchLimit );
}

// clGLClient::ReadPrivateData
int clGLClient::ReadPrivateData( const char* Group, int First, int Second )
{
    return Clients->ReadPrivateData( Group, First, Second );
}

// clGLClient::StorePrivateData
int clGLClient::StorePrivateData( const char* Group, int First, int Second, const char* Data,
    int Size )
{
    return Clients->StorePrivateData( Group, First, Second, Data, Size );
}

// clGLClient::ReadPublicData
int clGLClient::ReadPublicData( const char* Group, int First, int Second, const char* PlayerName )
{
    return Clients->ReadPublicData( Group, First, Second, PlayerName );
}

// clGLClient::StorePublicData
int clGLClient::StorePublicData( const char* Group, int First, int Second, const char* Data,
    int Size )
{
    return Clients->StorePublicData( Group, First, Second, Data, Size );
}

// clGLClient::GetLocalAddressText
bool clGLClient::GetLocalAddressText( char* Text )
{
    return Clients->GetLocalAddressText( Text );
}
