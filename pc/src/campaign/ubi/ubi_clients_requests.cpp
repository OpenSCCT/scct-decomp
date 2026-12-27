// ubi_clients_requests.cpp -- requests UbiClients hands on to one of its clients
//
// Each function passes its arguments unchanged. A request is named after the number of its message.

#include "clients.h"

// UbiClients::SendJoinWaitModule
bool UbiClients::SendJoinWaitModule()
{
    return Accounts->SendJoinWaitModule();
}

// UbiClients::SendPlayerInfo
bool UbiClients::SendPlayerInfo( const char* Name )
{
    return Accounts->SendPlayerInfo( Name );
}

// UbiClients::SendModifyUser
bool UbiClients::SendModifyUser( const char* Password, const char* First, const char* Second,
    const char* Third, const char* Fourth )
{
    return Accounts->SendModifyUser( Password, First, Second, Third, Fourth );
}

// UbiClients::SendNewUserRequest
bool UbiClients::SendNewUserRequest( const char* Version, const char* Name, const char* Password,
    const char* First, const char* Second, const char* Third, const char* Fourth )
{
    return Accounts->SendNewUserRequest( Version, Name, Password, First, Second, Third, Fourth );
}

// UbiClients::SendMessageOfTheDay
bool UbiClients::SendMessageOfTheDay( const char* Language )
{
    return Accounts->SendMessageOfTheDay( Language );
}

// UbiClients::SendDisconnectFriends
bool UbiClients::SendDisconnectFriends()
{
    return Friends->SendDisconnectFriends();
}

// UbiClients::SendAddFriend
bool UbiClients::SendAddFriend( const char* Name, const char* Text, int Number )
{
    return Friends->SendAddFriend( Name, Text, Number );
}

// UbiClients::SendDelFriend
bool UbiClients::SendDelFriend( const char* Name )
{
    return Friends->SendDelFriend( Name );
}

// UbiClients::SendPeerPlayer
bool UbiClients::SendPeerPlayer( const char* Name, const void* Info, int InfoSize )
{
    return Friends->SendPeerPlayer( Name, Info, InfoSize );
}

// UbiClients::ConfirmLobbyServer
bool UbiClients::ConfirmLobbyServer( int ServerId )
{
    return Lobby->ConfirmServer( ServerId );
}

// UbiClients::CloseLobby
bool UbiClients::CloseLobby()
{
    return Lobby->OnRouterLost();
}

// UbiClients::SendJoinLobby
bool UbiClients::SendJoinLobby( int GroupId, int ServerId, const char* Password, int Flags )
{
    return Lobby->SendJoinLobby( GroupId, ServerId, Password, Flags );
}

// UbiClients::SendLeaveGroup
bool UbiClients::SendLeaveGroup( int GroupId, int ServerId )
{
    return Lobby->SendLeaveGroup( GroupId, ServerId );
}

// UbiClients::SendStartMatch
bool UbiClients::SendStartMatch( int RoomId, int ServerId, unsigned int Number )
{
    return Lobby->SendStartMatch( RoomId, ServerId, Number );
}

// UbiClients::SendFinishMatch
bool UbiClients::SendFinishMatch( int RoomId, int ServerId )
{
    return Lobby->SendFinishMatch( RoomId, ServerId );
}

// UbiClients::SendPlayerMatchStarted
bool UbiClients::SendPlayerMatchStarted( int RoomId, int ServerId )
{
    return Lobby->SendPlayerMatchStarted( RoomId, ServerId );
}

// UbiClients::SendPlayerMatchFinished
bool UbiClients::SendPlayerMatchFinished( int RoomId, int ServerId )
{
    return Lobby->SendPlayerMatchFinished( RoomId, ServerId );
}

// UbiClients::SendKickPlayer
bool UbiClients::SendKickPlayer( int RoomId, int ServerId, const char* Name, const char* Reason )
{
    return Lobby->SendKickPlayer( RoomId, ServerId, Name, Reason );
}

// UbiClients::SendGameFinished
bool UbiClients::SendGameFinished( int RoomId, int ServerId )
{
    return Lobby->SendGameFinished( RoomId, ServerId );
}

// UbiClients::SendGameConnected
bool UbiClients::SendGameConnected( int RoomId, int ServerId )
{
    return Lobby->SendGameConnected( RoomId, ServerId );
}

// UbiClients::SendStartGame
bool UbiClients::SendStartGame( int RoomId, int ServerId )
{
    return Lobby->SendStartGame( RoomId, ServerId );
}

// UbiClients::SendGetGroupInfo
bool UbiClients::SendGetGroupInfo( int GroupId, int ServerId, int Number )
{
    return Lobby->SendGetGroupInfo( GroupId, ServerId, Number );
}

// UbiClients::SendBanPlayer
bool UbiClients::SendBanPlayer( int RoomId, int ServerId, const char* Name, const char* Reason )
{
    return Lobby->SendBanPlayer( RoomId, ServerId, Name, Reason );
}

// UbiClients::SendUnbanPlayer
bool UbiClients::SendUnbanPlayer( int RoomId, int ServerId, const char* Name )
{
    return Lobby->SendUnbanPlayer( RoomId, ServerId, Name );
}

// UbiClients::SendChangePlayerInfo
bool UbiClients::SendChangePlayerInfo( const void* Info, int InfoSize )
{
    return Lobby->SendChangePlayerInfo( Info, InfoSize );
}

// UbiClients::SendGetPlayerGroup
bool UbiClients::SendGetPlayerGroup( const char* Name )
{
    return Lobby->SendGetPlayerGroup( Name );
}

// UbiClients::SendLobbyRequest6d
bool UbiClients::SendLobbyRequest6d( const char* Game )
{
    return Lobby->SendRequest6d( Game );
}

// UbiClients::OpenLadders
bool UbiClients::OpenLadders( const char* Language )
{
    return Services->OpenLadders( Language );
}

// UbiClients::SendLadderRequest
int UbiClients::SendLadderRequest()
{
    return Services->SendLadderRequest();
}

// UbiClients::AskLadderPlayer
bool UbiClients::AskLadderPlayer( const char* PlayerName, int Count )
{
    return Services->AskLadderPlayer( PlayerName, Count );
}

// UbiClients::AskLadderRange
bool UbiClients::AskLadderRange( int First, int Count )
{
    return Services->AskLadderRange( First, Count );
}

// UbiClients::SetLadderFields
bool UbiClients::SetLadderFields( const char** FieldNames, unsigned int Count )
{
    return Services->SetLadderFields( FieldNames, Count );
}

// UbiClients::GetLadderSize
bool UbiClients::GetLadderSize( unsigned int RequestId, int* Size )
{
    return Services->GetLadderSize( RequestId, Size );
}

// UbiClients::GetLadderResultCount
bool UbiClients::GetLadderResultCount( unsigned int RequestId, int* Count )
{
    return Services->GetResultCount( RequestId, Count );
}

// UbiClients::SeekLadderResult
bool UbiClients::SeekLadderResult( unsigned int RequestId, unsigned int Index )
{
    return Services->SeekResult( RequestId, Index );
}

// UbiClients::NextLadderResult
bool UbiClients::NextLadderResult( unsigned int RequestId )
{
    return Services->NextResult( RequestId );
}

// UbiClients::GetLadderResultNumber
bool UbiClients::GetLadderResultNumber( unsigned int RequestId, const char* Name, int* Value )
{
    return Services->GetResultNumber( RequestId, Name, Value );
}

// UbiClients::GetLadderResultText
bool UbiClients::GetLadderResultText( unsigned int RequestId, const char* Name, char* Value )
{
    return Services->GetResultText( RequestId, Name, Value );
}

// UbiClients::DropLadderResults
void UbiClients::DropLadderResults( unsigned int RequestId )
{
    Services->DropResults( RequestId );
}

// UbiClients::SetLadderCallbacks
bool UbiClients::SetLadderCallbacks( clLadderQueryCallbacks* Callbacks )
{
    return Services->SetLadderCallbacks( static_cast<clLadderQueryCB*>( Callbacks ) );
}

// UbiClients::OpenAlgorithms
int UbiClients::OpenAlgorithms( const char* InName )
{
    return Services->OpenAlgorithms( InName );
}

// UbiClients::SendAccountSleep
bool UbiClients::SendAccountSleep()
{
    return Accounts->SendSleep();
}

// UbiClients::SendAccountWakeUp
bool UbiClients::SendAccountWakeUp()
{
    return Accounts->SendWakeUp();
}

// UbiClients::SendFriendList
bool UbiClients::SendFriendList()
{
    return Friends->SendFriendList();
}

// UbiClients::SendPagePlayer
bool UbiClients::SendPagePlayer( const char* Name, const char* Text )
{
    return Friends->SendPagePlayer( Name, Text );
}

// UbiClients::SendStatusChange
bool UbiClients::SendStatusChange( int First, int Second )
{
    return Friends->SendStatusChange( First, Second );
}

// UbiClients::SendChangeFriend
bool UbiClients::SendChangeFriend( const char* Name, const char* Text, int Number )
{
    return Friends->SendChangeFriend( Name, Text, Number );
}

// UbiClients::SendSearchPlayer
bool UbiClients::SendSearchPlayer( const char* Name, const char* First, const char* Second,
    const char* Third, const char* Fourth, int SearchKind, const char* Language )
{
    return Friends->SendSearchPlayer( Name, First, Second, Third, Fourth, SearchKind, Language );
}

// UbiClients::SendFriendsRequest98
bool UbiClients::SendFriendsRequest98( const char* Name )
{
    return Friends->SendRequest98( Name );
}

// UbiClients::SendNewMaster
bool UbiClients::SendNewMaster( int RoomId, int ServerId, const char* Name )
{
    return Lobby->SendNewMaster( RoomId, ServerId, Name );
}

// UbiClients::SendGetParentGroupId
bool UbiClients::SendGetParentGroupId( int GroupId, int ServerId )
{
    return Lobby->SendGetParentGroupId( GroupId, ServerId );
}

// UbiClients::SendUpdatePing
bool UbiClients::SendUpdatePing( int RoomId, int ServerId, unsigned short Ping )
{
    return Lobby->SendUpdatePing( RoomId, ServerId, Ping );
}

// UbiClients::SendLobbyRequest2e
bool UbiClients::SendLobbyRequest2e( int RoomId, int ServerId )
{
    return Lobby->SendRequest2e( RoomId, ServerId );
}

// UbiClients::SendUpdateGameInfo
bool UbiClients::SendUpdateGameInfo( int RoomId, int ServerId, const char* Info, int InfoSize,
    unsigned short Kind, const char* Text )
{
    return Lobby->SendUpdateGameInfo( RoomId, ServerId, Info, InfoSize, Kind, Text );
}

// UbiClients::SendLobbyRequest25
bool UbiClients::SendLobbyRequest25( int RoomId, int ServerId )
{
    return Lobby->SendRequest25( RoomId, ServerId );
}

// UbiClients::AskLadderPlaces
bool UbiClients::AskLadderPlaces( int First, int Count )
{
    return Services->AskLadderPlaces( First, Count );
}

// UbiClients::SetLadderConditions
bool UbiClients::SetLadderConditions( const CLadderCondition** Conditions, unsigned int Count )
{
    return Services->SetLadderConditions( Conditions, Count );
}

// UbiClients::GetLadderProperty
bool UbiClients::GetLadderProperty( unsigned int RequestId, const char* Name, char* Value )
{
    return Services->GetLadderProperty( RequestId, Name, Value );
}
