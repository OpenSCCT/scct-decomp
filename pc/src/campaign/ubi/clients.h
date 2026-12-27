// clients.h -- the clients behind clGLClient, the ubi.com library's front object
//
// None of these classes has type information: their names and the names of their members are
// invented.

#ifndef CAMPAIGN_UBI_CLIENTS_H
#define CAMPAIGN_UBI_CLIENTS_H

#include "account_client.h"
#include "lobby_client.h"
#include "friends_client.h"
#include "match_players.h"
#include "host_address.h"
#include "services.h"

// GetElapsedTime: the milliseconds since the last call.
unsigned int GetElapsedTime();

// CProxyHandler: hears of the services behind the router, and passes what it hears on as a
// message for ServiceClient.
class CProxyHandler : public clProxyHandler {
public:
    virtual ~CProxyHandler()
    {
    }

    virtual void OnLogin( unsigned short ProxyId, unsigned short Result,
        clDataList* Values );
    virtual void OnJoinWaitModule( unsigned short ProxyId, unsigned short Result,
        clDataList* Values );
    virtual void OnLoginWaitModule( unsigned short ProxyId, unsigned short Result,
        clDataList* Values );
    virtual void OnMessage( unsigned short ProxyId, unsigned short MessageType, unsigned int RequestId,
        clDataList* Data );
};

// UbiClients: owns the connection to the router and the clients that share it.
class UbiClients : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum { FromRouter = 2, FromLobby = 8, FromServices = 0x10 };
    enum { ErrorNotConnected = 0x8225ffff, ErrorNoServices = 0x8223ffff };

    UbiClients();
    ~UbiClients();

    void AddServiceMessage( CCurMessage* Message );
    int GetMessageType( const CCurMessage* Message );
    void CheckConnections();
    void Receive( int From, unsigned int Limit );
    void OnRouterMessage( CCurMessage* Message );
    void OnLobbyMessage( CCurMessage* Message );
    void OnServiceMessage( CCurMessage* Message );
    bool TickAccounts( unsigned int Limit, unsigned int DispatchLimit );
    bool OpenRouter( const char* Address, int Port );
    bool SendLoginWaitModule( const char* InName );
    bool SendLogin( const char* InName, const char* InPassword, const char* InVersion, bool bFlag );
    bool TickQueries( unsigned int Limit, unsigned int DispatchLimit );
    bool SendLoginFriends( int First, int Second );
    int SendIgnoreList();
    bool TickLobby( unsigned int Limit, unsigned int DispatchLimit );
    bool OpenLobby( const char* InName, signed char Flag, unsigned short LocalPort );
    bool SendJoinRoom( int RoomId, int ServerId, const char* Password, bool bFlag,
        const char* GameVersion, int Flags );
    bool SendCreateRoom( int GroupId, int ServerId, const char* InName, const char* Game,
        unsigned short Kind, unsigned short MaxPlayers, unsigned short MaxVisitors,
        const char* Info, int InfoSize, const char* SecondBlock, int SecondBlockSize,
        const char* Password, const char* Version, const char* GameVersion );
    bool SendUpdateGroupSettings( int RoomId, int ServerId, signed char unk_a2, signed char unk_a3,
        signed char unk_a4, int MaxPlayers, int MaxVisitors, const char* Password, const void* Info,
        int InfoSize, const void* SecondBlock, int SecondBlockSize );
    bool SetLoginCallbacks( clLoginCallbacks* Callbacks );
    bool SetFriendsCallbacks( clFriendsCallbacks* Callbacks );
    bool SetLobbyCallbacks( clLobbyCallbacks* Callbacks );
    bool SetPersistentCallbacks( clPersistentCallbacks* Callbacks );
    bool SetLadderCallbacks( clLadderQueryCallbacks* Callbacks );
    int SendAddIgnoreFriend( const char* InName );
    int SendDelIgnoreFriend( const char* InName );
    bool OpenResults( int Id );
    bool SetResult( const char* InName, int Key, int Value );
    bool SendResults( int RoomId, int ServerId );
    bool CloseResults();
    bool SendGameReady( int RoomId, int ServerId, const void* Block, int BlockSize,
        unsigned short Kind, const char* InText );
    bool TickServices( unsigned int Limit, unsigned int DispatchLimit );
    bool CloseLadders();
    void TickLadders( unsigned int Limit, unsigned int DispatchLimit );
    bool AskLadder( const char* InName, int In2c, int In30 );
    bool AskPlayers( const char** Names, unsigned Count, bool bExact );
    bool SetLadderGroup( const char* InName, bool bFlag );
    int CloseAlgorithms();
    int TickAlgorithms( unsigned int Limit, unsigned int DispatchLimit );
    int CallAlgorithm( unsigned int Function, const AlgorithmValue* Values, int Count,
        AlgorithmCallback Callback, void* UserData, unsigned int* CallId );

    // Requests that go to one of the clients as they are.
    bool CloseRouter();
    bool SendJoinWaitModule();
    bool SendPlayerInfo( const char* Name );
    bool SendModifyUser( const char* Password, const char* First, const char* Second,
        const char* Third, const char* Fourth );
    bool SendNewUserRequest( const char* Version, const char* Name, const char* Password,
        const char* First, const char* Second, const char* Third, const char* Fourth );
    bool SendMessageOfTheDay( const char* Language );
    bool SendDisconnectFriends();
    bool SendAddFriend( const char* Name, const char* Text, int Number );
    bool SendDelFriend( const char* Name );
    bool SendPeerPlayer( const char* Name, const void* Info, int InfoSize );
    bool ConfirmLobbyServer( int ServerId );
    bool CloseLobby();
    bool SendJoinLobby( int GroupId, int ServerId, const char* Password, int Flags );
    bool SendLeaveGroup( int GroupId, int ServerId );
    bool SendStartMatch( int RoomId, int ServerId, unsigned int Number );
    bool SendFinishMatch( int RoomId, int ServerId );
    bool SendPlayerMatchStarted( int RoomId, int ServerId );
    bool SendPlayerMatchFinished( int RoomId, int ServerId );
    bool SendKickPlayer( int RoomId, int ServerId, const char* Name, const char* Reason );
    bool SendGameFinished( int RoomId, int ServerId );
    bool SendGameConnected( int RoomId, int ServerId );
    bool SendStartGame( int RoomId, int ServerId );
    bool SendGetGroupInfo( int GroupId, int ServerId, int Number );
    bool SendBanPlayer( int RoomId, int ServerId, const char* Name, const char* Reason );
    bool SendUnbanPlayer( int RoomId, int ServerId, const char* Name );
    bool SendChangePlayerInfo( const void* Info, int InfoSize );
    bool SendGetPlayerGroup( const char* Name );
    bool SendLobbyRequest6d( const char* Game );
    bool OpenLadders( const char* Language );
    int SendLadderRequest();
    bool AskLadderPlayer( const char* PlayerName, int Count );
    bool AskLadderRange( int First, int Count );
    bool SetLadderFields( const char** FieldNames, unsigned int Count );
    bool GetLadderSize( unsigned int RequestId, int* Size );
    bool GetLadderResultCount( unsigned int RequestId, int* Count );
    bool SeekLadderResult( unsigned int RequestId, unsigned int Index );
    bool NextLadderResult( unsigned int RequestId );
    bool GetLadderResultNumber( unsigned int RequestId, const char* Name, int* Value );
    bool GetLadderResultText( unsigned int RequestId, const char* Name, char* Value );
    void DropLadderResults( unsigned int RequestId );
    int OpenAlgorithms( const char* InName );

    bool SendAccountSleep();
    bool SendAccountWakeUp();
    bool SendFriendList();
    bool SendPagePlayer( const char* Name, const char* Text );
    bool SendStatusChange( int First, int Second );
    bool SendChangeFriend( const char* Name, const char* Text, int Number );
    bool SendSearchPlayer( const char* Name, const char* First, const char* Second,
        const char* Third, const char* Fourth, int SearchKind, const char* Language );
    bool SendFriendsRequest98( const char* Name );
    bool SendNewMaster( int RoomId, int ServerId, const char* Name );
    bool SendGetParentGroupId( int GroupId, int ServerId );
    bool SendUpdatePing( int RoomId, int ServerId, unsigned short Ping );
    bool SendLobbyRequest2e( int RoomId, int ServerId );
    bool SendUpdateGameInfo( int RoomId, int ServerId, const char* Info, int InfoSize,
        unsigned short Kind, const char* Text );
    bool SendLobbyRequest25( int RoomId, int ServerId );
    bool AskLadderPlaces( int First, int Count );
    bool SetLadderConditions( const CLadderCondition** Conditions, unsigned int Count );
    bool GetLadderProperty( unsigned int RequestId, const char* Name, char* Value );
    bool OpenPersistentData();
    bool ClosePersistentData();
    bool TickPersistentData( unsigned int Limit, unsigned int DispatchLimit );
    int ReadPrivateData( const char* Group, int First, int Second );
    int StorePrivateData( const char* Group, int First, int Second, const char* Data, int Size );
    int ReadPublicData( const char* Group, int First, int Second, const char* PlayerName );
    int StorePublicData( const char* Group, int First, int Second, const char* Data, int Size );
    bool GetLocalAddressText( char* Text );

    // The game's own functions, one by one.
    bool SetPlayerInfoCallback( clLoginCB::PlayerInfoProc Callback );
    bool SetJoinWaitModuleCallback( clLoginCB::JoinWaitModuleProc Callback );
    bool SetLoginCallback( clLoginCB::LoginProc Callback );
    bool SetLoginWaitModuleCallback( clLoginCB::LoginWaitModuleProc Callback );
    bool SetSystemPageCallback( clLoginCB::SystemPageProc Callback );
    bool SetRouterLostCallback( clLoginCB::RouterLostProc Callback );
    bool SetNewUserRequestCallback( clLoginCB::NewUserRequestProc Callback );
    bool SetModifyUserCallback( clLoginCB::ModifyUserProc Callback );
    bool SetMessageOfTheDayCallback( clLoginCB::MessageOfTheDayProc Callback );
    bool SetLoginFriendsCallback( clFriendsCB::LoginFriendsProc Callback );
    bool SetAddFriendCallback( clFriendsCB::AddFriendProc Callback );
    bool SetDelFriendCallback( clFriendsCB::DelFriendProc Callback );
    void SetAddIgnoreFriendCallback( clFriendsCB::AddIgnoreFriendProc Callback );
    void SetDelIgnoreFriendCallback( clFriendsCB::DelIgnoreFriendProc Callback );
    void SetIgnoreListCallback( clFriendsCB::IgnoreListProc Callback );
    void SetIgnoreFriendCallback( clFriendsCB::IgnoreFriendProc Callback );
    bool SetPagerCallback( clFriendsCB::PagerProc Callback );
    bool SetPagePlayerCallback( clFriendsCB::PagePlayerProc Callback );
    bool SetPeerMsgCallback( clFriendsCB::PeerMsgProc Callback );
    bool SetPeerPlayerCallback( clFriendsCB::PeerPlayerProc Callback );
    bool SetStatusChangeCallback( clFriendsCB::StatusChangeProc Callback );
    bool SetChangeFriendCallback( clFriendsCB::ChangeFriendProc Callback );
    bool SetUpdateFriendCallback( clFriendsCB::UpdateFriendProc Callback );
    bool SetSearchPlayerCallback( clFriendsCB::SearchPlayerProc Callback );
    bool SetMessage98Callback( clFriendsCB::Message98Proc Callback );
    bool SetLobbyLoginCallback( clLobbyCB::LobbyLoginProc Callback );
    bool SetServerLeftCallback( clLobbyCB::ServerLeftProc Callback );
    bool SetDisconnectedCallback( clLobbyCB::DisconnectedProc Callback );
    bool SetLobbyAddedCallback( clLobbyCB::LobbyAddedProc Callback );
    bool SetRoomAddedCallback( clLobbyCB::RoomAddedProc Callback );
    bool SetLobbyInfoCallback( clLobbyCB::LobbyInfoProc Callback );
    bool SetRoomInfoCallback( clLobbyCB::RoomInfoProc Callback );
    bool SetGetGroupInfoCallback( clLobbyCB::GetGroupInfoProc Callback );
    bool SetCreateRoomCallback( clLobbyCB::CreateRoomProc Callback );
    bool SetJoinLobbyCallback( clLobbyCB::JoinLobbyProc Callback );
    bool SetJoinRoomCallback( clLobbyCB::JoinRoomProc Callback );
    bool SetPlayerJoinedCallback( clLobbyCB::PlayerJoinedProc Callback );
    bool SetPlayerLeftCallback( clLobbyCB::PlayerLeftProc Callback );
    bool SetGroupRemovedCallback( clLobbyCB::GroupRemovedProc Callback );
    bool SetStartMatchCallback( clLobbyCB::StartMatchProc Callback );
    bool SetNewMasterCallback( clLobbyCB::NewMasterProc Callback );
    bool SetMasterChangedCallback( clLobbyCB::MasterChangedProc Callback );
    bool SetFinishMatchCallback( clLobbyCB::FinishMatchProc Callback );
    bool SetKickPlayerCallback( clLobbyCB::KickPlayerProc Callback );
    bool SetKickedCallback( clLobbyCB::KickedProc Callback );
    bool SetGetParentGroupIdCallback( clLobbyCB::GetParentGroupIdProc Callback );
    bool SetMessage2eCallback( clLobbyCB::Message2eProc Callback );
    bool SetLeaveGroupCallback( clLobbyCB::LeaveGroupProc Callback );
    bool SetGroupConfigUpdateCallback( clLobbyCB::GroupConfigUpdateProc Callback );
    bool SetMatchStartedCallback( clLobbyCB::MatchStartedProc Callback );
    bool SetUpdateGroupSettingsCallback( clLobbyCB::UpdateGroupSettingsProc Callback );
    bool SetSubmitMatchResultsCallback( clLobbyCB::SubmitMatchResultsProc Callback );
    bool SetUpdatePingCallback( clLobbyCB::UpdatePingProc Callback );
    bool SetStartGameCallback( clLobbyCB::StartGameProc Callback );
    bool SetGameReadyCallback( clLobbyCB::GameReadyProc Callback );
    bool SetGameStartedCallback( clLobbyCB::GameStartedProc Callback );
    bool SetMemberListCallback( clLobbyCB::MemberListProc Callback );
    bool SetUpdateGameInfoCallback( clLobbyCB::UpdateGameInfoProc Callback );
    bool SetBanPlayerCallback( clLobbyCB::BanPlayerProc Callback );
    bool SetUnbanPlayerCallback( clLobbyCB::UnbanPlayerProc Callback );
    bool SetBannedPlayerListCallback( clLobbyCB::BannedPlayerListProc Callback );
    bool SetRoomClosedCallback( clLobbyCB::RoomClosedProc Callback );
    bool SetMatchReadyCallback( clLobbyCB::MatchReadyProc Callback );
    bool SetWakeUpCallback( clLobbyCB::WakeUpProc Callback );
    bool SetChangePlayerInfoCallback( clLobbyCB::ChangePlayerInfoProc Callback );
    bool SetPlayerInfoChangedCallback( clLobbyCB::PlayerInfoChangedProc Callback );
    bool SetGetPlayerGroupCallback( clLobbyCB::GetPlayerGroupProc Callback );
    bool SetPlayerStatusChangedCallback( clLobbyCB::PlayerStatusChangedProc Callback );
    bool SetMatchResultsCallback( clLobbyCB::MatchResultsProc Callback );
    bool SetPersistentReadyCallback( clPersistentCB::ReadyProc Callback );
    bool SetPersistentLostCallback( clPersistentCB::LostProc Callback );
    bool SetPersistentStoredCallback( clPersistentCB::StoredProc Callback );
    bool SetPersistentReadCallback( clPersistentCB::ReadProc Callback );
    bool SetLadderAnswerCallback( clLadderQueryCB::AnswerProc Callback );

    char Name[0x10];
    char Password[0x11];
    char Version[0x21];
    char LocalAddress[0x81];
    char LocalNetmask[0x81];
    bool bRouterConnected;
    bool bServicesConnected;
    bool bLobbyConnected;
    unsigned char unk_14b;
    CConnection* Router;
    AccountClient* Accounts;
    FriendsClient* Friends;
    LobbyClient* Lobby;
    ServiceClient* Services;
    clMatchResults* MatchResults;
    CMsgQueue* AccountMessages;
    CMsgQueue FriendsMessages;
    CMsgQueue LobbyMessages;
    CMsgQueue ServiceMessages;
    int unk_1a4;
    CProxyHandler* Handler;
};

// The clients of the program: the last ones made.
extern UbiClients* Clients;

bool OpenClients();
bool CloseClients();

#endif
