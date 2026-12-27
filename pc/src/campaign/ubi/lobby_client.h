// lobby_client.h -- the lobby client of the ubi.com library
//
// The class has no type information: its name and the names of its members are invented. A
// request and a reader carry the number of their message type.

#ifndef CAMPAIGN_UBI_LOBBY_CLIENT_H
#define CAMPAIGN_UBI_LOBBY_CLIENT_H

#include "ubi_string.h"

#include "ubi_callbacks.h"
#include "connection.h"
#include "lobby_servers.h"

// The lobby client: one connection to the lobby server a game is played through.
class LobbyClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    LobbyClient();
    ~LobbyClient();
    void WaitFor( int MessageType );
    bool CheckReply( unsigned short MessageType, unsigned char* Result, int* Error );
    bool ReadJoined( int* Parts, unsigned short* AnsweredKind, int* GroupId );
    unsigned short ReadLeft();
    int GetBlockSize( const clDataList* Data );
    bool ReadBlockSize( int* InfoSize );
    bool ReadRoom( const clDataList* Data, short* Kind, char* Name, int* RoomId,
        int* ServerId, int* GroupId, int* Flags, short* unk_a6, char* Host, char* unk_a8,
        char* unk_a9, char* Version, char* Game, void* Info, int InfoSize, unsigned int* MaxPlayers,
        unsigned int* NumPlayers, unsigned int* MaxVisitors, unsigned int* NumVisitors, char* Address, char* LocalAddress,
        int* Port );
    bool ReadRoom( const clDataList* Data, short* Kind, char* Name, int* GroupId,
        int* ServerId, int* ParentId, int* Flags, short* unk_a6, char* Host, char* unk_a8,
        char* unk_a9, void* Info, int InfoSize, unsigned int* MaxPlayers, unsigned int* NumPlayers, int* Port );
    bool OpenConnection( CConnection* InRouter, CMsgQueue* InMessages,
        const char* Name, const char* LocalAddress, const char* LocalNetmask );
    bool OnServerRemoved();
    bool SendLogon( const char* Name, signed char InFlag, unsigned short InLocalPort );
    bool ConfirmServer( int ServerId );

    bool SendJoinLobby( int GroupId, int ServerId, const char* Password, int Flags );
    bool SendJoinRoom( int RoomId, int ServerId, const char* Password, bool bFlag,
        const char* GameVersion, int Flags );
    bool SendLeaveGroup( int GroupId, int ServerId );
    bool SendCreateRoom( int GroupId, int ServerId, const char* Name, const char* Game,
        unsigned short Kind, unsigned short MaxPlayers, unsigned short MaxVisitors,
        const char* Info, int InfoSize, const char* SecondBlock, int SecondBlockSize,
        const char* Password, const char* Version, const char* GameVersion );
    bool SendStartMatch( int RoomId, int ServerId, unsigned int Number );
    bool SendFinishMatch( int RoomId, int ServerId );
    bool SendPlayerMatchStarted( int RoomId, int ServerId );

    bool CloseConnection();
    bool IsConnected();
    CCurMessage* GetMessage();
    bool OnRouterLost();
    bool OnConnectionLost();
    bool OnLobbyServerLogin();
    bool SendSubmitMatchResults( int RoomId, int ServerId, const clDataList* Data );
    bool SendUpdateGroupSettings( int RoomId, int ServerId, signed char unk_a2, signed char unk_a3,
        signed char unk_a4, int MaxPlayers, int MaxVisitors, const char* Password, const void* Info,
        int InfoSize, const void* SecondBlock, int SecondBlockSize );
    bool SendGameReady( int RoomId, int ServerId, const void* Block, int BlockSize,
        const char* Name, unsigned short Kind );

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
    bool SendRequest6d( const char* Game );
    bool SendNewMaster( int RoomId, int ServerId, const char* Name );
    bool SendSleep();
    bool SendWakeUp();
    bool SendGetParentGroupId( int GroupId, int ServerId );
    bool SendUpdatePing( int RoomId, int ServerId, unsigned short Ping );
    bool SendRequest2e( int RoomId, int ServerId );
    bool SendRequest25( int RoomId, int ServerId );
    bool SendUpdateGameInfo( int RoomId, int ServerId, const char* Info, int InfoSize,
        unsigned short Kind, const char* Text );
    // EnterRoom: reads the description of a room and makes its server the room server.
    bool EnterRoom( const clDataList* Data, short* Kind, char* Name, int* GroupId,
        int* ServerId, int* ParentId, int* Flags, short* unk_a6, char* Host, char* unk_a8,
        char* unk_a9, void* Info, int InfoSize, unsigned int* MaxPlayers, unsigned int* NumPlayers, int* Port );
    bool EnterRoom( const clDataList* Data, short* Kind, char* Name, int* RoomId,
        int* ServerId, int* GroupId, int* Flags, short* unk_a6, char* Host, char* unk_a8,
        char* unk_a9, char* Version, char* Game, void* Info, int InfoSize, unsigned int* MaxPlayers,
        unsigned int* NumPlayers, unsigned int* MaxVisitors, unsigned int* NumVisitors, char* Address, char* LocalAddress,
        int* Port );

    // EnterAddedRoom: the same for a room that was added.
    bool EnterAddedRoom( const clDataList* Data, short* Kind, char* Name, int* GroupId,
        int* ServerId, int* ParentId, int* Flags, short* unk_a6, char* Host, char* unk_a8,
        char* unk_a9, void* Info, int InfoSize, unsigned int* MaxPlayers, unsigned int* NumPlayers, int* Port );
    bool EnterAddedRoom( const clDataList* Data, short* Kind, char* Name, int* RoomId,
        int* ServerId, int* GroupId, int* Flags, short* unk_a6, char* Host, char* unk_a8,
        char* unk_a9, char* Version, char* Game, void* Info, int InfoSize, unsigned int* MaxPlayers,
        unsigned int* NumPlayers, unsigned int* MaxVisitors, unsigned int* NumVisitors, char* Address, char* LocalAddress,
        int* Port );

    bool ReadGetGroupInfo( unsigned char* Result, int* Error, int* GroupId );
    bool ReadBinary( int* RoomId, int* ServerId, char* Info, const int* InfoSize, char* First,
        char* Second, unsigned short* Kind );
    bool SetCallbacks( clLobbyCB* InCallbacks );
    bool CheckIdle();
    void SetConnected( bool bInConnected )
    {
        bConnected = bInConnected;
    }
    bool ReadLobbyLogin( unsigned char* Result, int* Error );
    bool ReadJoinLobby( unsigned char* Result, int* Error, char* Name, int* GroupId,
        int* ServerId );
    bool ReadJoinRoom( unsigned char* Result, int* Error, char* Name, int* RoomId, int* ServerId );
    bool ReadJoinLobbyServer( unsigned char* Result, int* Error );
    bool ReadGroupRemoved( int* GroupId, int* ServerId );
    bool ReadPlayerLeft( char* Name, int* GroupId, int* ServerId );
    bool ReadCreateRoom( unsigned char* Result, int* Error, char* Name, int* RoomId,
        int* ServerId );
    bool ReadStartMatch( unsigned char* Result, int* Error, int* RoomId, int* ServerId );
    bool ReadMasterChanged( int* RoomId, int* ServerId, char* First, char* Second, char* Third );
    bool ReadNewMaster( unsigned char* Result, int* Error, char* Name, int* RoomId, int* ServerId );
    bool ReadKickPlayer( unsigned char* Result, int* Error, char* Name, int* RoomId,
        int* ServerId );
    bool ReadKicked( int* RoomId, int* ServerId, char* Reason );
    bool ReadGroupConfigUpdate( int* RoomId, int* ServerId, int* Flags );
    bool ReadGetParentGroupId( unsigned char* Result, int* Error, int* GroupId, int* ServerId,
        int* ParentId );
    bool ReadLeaveGroup( unsigned char* Result, int* Error, int* GroupId, int* ServerId );
    bool ReadMatchStarted( int* RoomId, int* ServerId, unsigned int* MatchId );
    bool ReadUpdateGroupSettings( unsigned char* Result, int* Error, int* RoomId, int* ServerId );
    bool ReadSubmitMatchResults( unsigned char* Result, int* Error, int* MatchId );
    bool ReadUpdatePing();
    bool ReadStartGame( unsigned char* Result, int* Error, int* RoomId, int* ServerId );
    bool ReadGameReady( unsigned char* Result, int* Error, int* RoomId, int* ServerId );
    bool ReadUpdateGameInfo( unsigned char* Result, int* Error, int* RoomId, int* ServerId );
    bool ReadBanPlayer( unsigned char* Result, int* Error, int* RoomId, int* ServerId, char* Name );
    bool ReadUnbanPlayer( unsigned char* Result, int* Error, int* RoomId, int* ServerId,
        char* Name );
    bool ReadRoomClosed( int* RoomId, int* ServerId, char* Text );
    bool ReadMatchReady( int* RoomId, int* ServerId );
    bool ReadLobbyServerLeft( int* ServerId );
    bool ReadWakeUp( int* ServerId );
    bool ReadChangePlayerInfo( unsigned char* Result, int* Error );

    // HasName: whether the names asked for hold a name, or there are none.
    bool HasName( const char* Name );

    // SetNames: takes the names from a text, where they stand between separators.
    void SetNames( const char* Text );

    // OnMessage<number>: hands a message of one type to the callbacks.
    bool OnWakeUp();
    bool OnLeaveGroup();
    bool OnGetGroupInfo();
    bool OnKickPlayer();
    bool OnCreateRoom();
    bool OnGetParentGroupId();
    bool OnStartGame();
    bool OnStartMatch();
    bool OnLobbyServerLeft();
    bool OnLobbyLogin();
    bool OnJoinLobby();
    bool OnJoinRoom();
    bool OnNewMaster();
    bool OnSubmitMatchResults();
    bool OnUpdateGroupSettings();
    bool OnUpdatePing();
    bool OnGameReady();
    bool OnBanPlayer();
    bool OnUnbanPlayer();
    bool OnUpdateGameInfo();
    bool OnChangePlayerInfo();
    bool OnFinishMatch();
    bool OnMessage2e();
    bool OnPlayerJoined();
    bool OnPlayerLeft();
    bool OnGroupInfo();
    bool OnGroupAdded();
    bool OnGroupRemoved();
    bool OnGameStarted();
    bool OnGroupConfigUpdate();
    bool OnMasterChanged();
    bool OnKicked();
    bool OnMatchStarted();
    bool OnRoomClosed();
    bool OnBannedPlayerList();
    bool OnMatchReady();
    bool OnPlayerInfoChanged();
    bool OnPlayerStatusChanged();
    bool OnMatchResults();
    bool OnGetPlayerGroup();
    bool OnMemberList();

    // The game's own functions, one by one.
    bool SetLobbyLoginCallback( clLobbyCB::LobbyLoginProc Callback );
    bool SetServerLeftCallback( clLobbyCB::ServerLeftProc Callback );
    bool SetDisconnectedCallback( clLobbyCB::DisconnectedProc Callback );
    bool SetLobbyAddedCallback( clLobbyCB::LobbyAddedProc Callback );
    bool SetRoomAddedCallback( clLobbyCB::RoomAddedProc Callback );
    bool SetLobbyInfoCallback( clLobbyCB::LobbyInfoProc Callback );
    bool SetRoomInfoCallback( clLobbyCB::RoomInfoProc Callback );
    bool SetGetGroupInfoCallback( clLobbyCB::GetGroupInfoProc Callback );
    bool SetCreateRoomCallback( clLobbyCB::CreateRoomProc Callback );
    bool SetJoinRoomCallback( clLobbyCB::JoinRoomProc Callback );
    bool SetJoinLobbyCallback( clLobbyCB::JoinLobbyProc Callback );
    bool SetPlayerJoinedCallback( clLobbyCB::PlayerJoinedProc Callback );
    bool SetPlayerLeftCallback( clLobbyCB::PlayerLeftProc Callback );
    bool SetStartMatchCallback( clLobbyCB::StartMatchProc Callback );
    bool SetGroupRemovedCallback( clLobbyCB::GroupRemovedProc Callback );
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

    unsigned char unk_04[4];
    CCurMessage* Message;
    CConnection* Router;
    CLobbySrvConnectionList* Connection;
    clLobbyCB* Callbacks;
    bool bUserCallbacks;
    bool bConnected;
    signed char Flag;
    unsigned char unk_1b;
    unsigned short LocalPort;
    unsigned char unk_1e[2];
    CMsgQueue* Messages;
    ExtAlloc::set<clDataText> Names;
};

#endif
