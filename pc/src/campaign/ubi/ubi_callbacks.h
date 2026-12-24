// ubi_callbacks.h -- what the ubi.com library reports to the game, service by service
//
// Every cl..Callbacks class is an interface the game can implement; the cl..CB class of the same name
// implements it with one optional function each: a slot passes its arguments on when the function was
// given. The class names and their bases come from the type information; every other name is
// invented, and a function whose meaning is open is known by its slot.

#ifndef CAMPAIGN_UBI_UBI_CALLBACKS_H
#define CAMPAIGN_UBI_UBI_CALLBACKS_H

#include "cl_extalloc.h"

// clFriendsCallbacks: what the friends service reports.
class clFriendsCallbacks {
public:
    virtual void OnLoginFriends( unsigned char Result, int Error ) = 0;
    virtual void OnAddFriend( unsigned char Result, int Error, const char* Name ) = 0;
    virtual void OnDelFriend( unsigned char Result, int Error, const char* Name ) = 0;
    virtual void OnAddIgnoreFriend( int Status, const char* Name ) = 0;
    virtual void OnDelIgnoreFriend( int Status, const char* Name ) = 0;
    virtual void OnIgnoreList( int Status ) = 0;
    virtual void OnIgnoreFriend( const char* Name ) = 0;
    virtual void OnPager( const char* First, const char* Second, const char* Third ) = 0;
    virtual void OnPagePlayer( unsigned char Result, int Error, const char* Name ) = 0;
    virtual void OnPeerMsg( const char* Name, void* Info, unsigned int InfoSize ) = 0;
    virtual void OnPeerPlayer( unsigned char Result, int Error, const char* Name ) = 0;
    virtual void OnChangeFriend( unsigned char Result, int Error ) = 0;
    virtual void OnStatusChange( unsigned char Result, int Error ) = 0;
    virtual void OnUpdateFriend( const char* Name, int Status, const char* SecondText, int Second,
        int Third, const char* Game ) = 0;
    virtual void OnSearchPlayer( unsigned char Result, int Error, const char* Name, int Number,
        const char* SecondText ) = 0;
    virtual void OnMessage98( unsigned char Result, int Error, const char* First,
        const char* Second, const char* Third ) = 0;
};

// clFriendsCB: the friends callbacks as functions, each of which may be missing.
class clFriendsCB : public clFriendsCallbacks, public virtual clExtalloc_Override_Baseclass {
public:
    clFriendsCB();
    virtual ~clFriendsCB();

    virtual void OnLoginFriends( unsigned char Result, int Error );
    virtual void OnAddFriend( unsigned char Result, int Error, const char* Name );
    virtual void OnDelFriend( unsigned char Result, int Error, const char* Name );
    virtual void OnAddIgnoreFriend( int Status, const char* Name );
    virtual void OnDelIgnoreFriend( int Status, const char* Name );
    virtual void OnIgnoreList( int Status );
    virtual void OnIgnoreFriend( const char* Name );
    virtual void OnPager( const char* First, const char* Second, const char* Third );
    virtual void OnPagePlayer( unsigned char Result, int Error, const char* Name );
    virtual void OnPeerMsg( const char* Name, void* Info, unsigned int InfoSize );
    virtual void OnPeerPlayer( unsigned char Result, int Error, const char* Name );
    virtual void OnChangeFriend( unsigned char Result, int Error );
    virtual void OnStatusChange( unsigned char Result, int Error );
    virtual void OnUpdateFriend( const char* Name, int Status, const char* SecondText, int Second,
        int Third, const char* Game );
    virtual void OnSearchPlayer( unsigned char Result, int Error, const char* Name, int Number,
        const char* SecondText );
    virtual void OnMessage98( unsigned char Result, int Error, const char* First,
        const char* Second, const char* Third );

    void ( __stdcall* LoginFriendsCallback )( unsigned char, int );
    void ( __stdcall* AddFriendCallback )( unsigned char, int, const char* );
    void ( __stdcall* DelFriendCallback )( unsigned char, int, const char* );
    void ( __stdcall* AddIgnoreFriendCallback )( int, const char* );
    void ( __stdcall* DelIgnoreFriendCallback )( int, const char* );
    void ( __stdcall* IgnoreListCallback )( int );
    void ( __stdcall* IgnoreFriendCallback )( const char* );
    void ( __stdcall* PagerCallback )( const char*, const char*, const char* );
    void ( __stdcall* PagePlayerCallback )( unsigned char, int, const char* );
    void ( __stdcall* PeerMsgCallback )( const char*, void*, unsigned int );
    void ( __stdcall* PeerPlayerCallback )( unsigned char, int, const char* );
    void ( __stdcall* ChangeFriendCallback )( unsigned char, int );
    void ( __stdcall* StatusChangeCallback )( unsigned char, int );
    void ( __stdcall* UpdateFriendCallback )( const char*, int, const char*, int, int,
        const char* );
    void ( __stdcall* SearchPlayerCallback )( unsigned char, int, const char*, int, const char* );
    void ( __stdcall* Message98Callback )( unsigned char, int, const char*, const char*,
        const char* );
};

// clLoginCallbacks: what the login service reports.
class clLoginCallbacks {
public:
    virtual void OnPlayerInfo( unsigned char Result, const char* First, const char* Second,
        const char* Third, const char* Fourth, const char* Fifth, const char* Sixth,
        const char* Seventh, int Error ) = 0;
    virtual void OnJoinWaitModule( unsigned char Result, const char* Address, unsigned char Flag,
        int Error ) = 0;
    virtual void OnLogin( unsigned char Result, int Error ) = 0;
    virtual void OnLoginWaitModule( unsigned char Result, int Error ) = 0;
    virtual void OnSystemPage( int Number, const char* Text ) = 0;
    virtual void OnRouterLost() = 0;
    virtual void OnNewUserRequest( unsigned char Result, int Error ) = 0;
    virtual void OnModifyUser( unsigned char Result, int Error ) = 0;
    virtual void OnMessageOfTheDay( unsigned char Result, const char* UbiText,
        const char* GameText, int Error ) = 0;
};

// clLoginCB: the login callbacks as functions, each of which may be missing.
class clLoginCB : public clLoginCallbacks, public virtual clExtalloc_Override_Baseclass {
public:
    clLoginCB();
    virtual ~clLoginCB();

    virtual void OnPlayerInfo( unsigned char Result, const char* First, const char* Second,
        const char* Third, const char* Fourth, const char* Fifth, const char* Sixth,
        const char* Seventh, int Error );
    virtual void OnJoinWaitModule( unsigned char Result, const char* Address, unsigned char Flag,
        int Error );
    virtual void OnLogin( unsigned char Result, int Error );
    virtual void OnLoginWaitModule( unsigned char Result, int Error );
    virtual void OnSystemPage( int Number, const char* Text );
    virtual void OnRouterLost();
    virtual void OnNewUserRequest( unsigned char Result, int Error );
    virtual void OnModifyUser( unsigned char Result, int Error );
    virtual void OnMessageOfTheDay( unsigned char Result, const char* UbiText,
        const char* GameText, int Error );

    void ( __stdcall* PlayerInfoCallback )( unsigned char, const char*, const char*, const char*,
        const char*, const char*, const char*, const char*, int );
    void ( __stdcall* JoinWaitModuleCallback )( unsigned char, const char*, unsigned char, int );
    void ( __stdcall* LoginCallback )( unsigned char, int );
    void ( __stdcall* LoginWaitModuleCallback )( unsigned char, int );
    void ( __stdcall* SystemPageCallback )( int, const char* );
    void ( __stdcall* RouterLostCallback )();
    void ( __stdcall* NewUserRequestCallback )( unsigned char, int );
    void ( __stdcall* ModifyUserCallback )( unsigned char, int );
    void ( __stdcall* MessageOfTheDayCallback )( unsigned char, const char*, const char*, int );
};

// clLadderQueryCallbacks: what the ladder service reports.
class clLadderQueryCallbacks {
public:
    virtual void OnAnswer( unsigned char Result, int Error, int RequestId ) = 0;
};

// clLadderQueryCB: the ladder callbacks as functions, each of which may be missing.
class clLadderQueryCB : public clLadderQueryCallbacks,
                 public virtual clExtalloc_Override_Baseclass {
public:
    clLadderQueryCB();
    virtual ~clLadderQueryCB();

    virtual void OnAnswer( unsigned char Result, int Error, int RequestId );

    void ( __stdcall* AnswerCallback )( unsigned char, int, int );
};

// clPersistentCallbacks: what the storage service reports.
class clPersistentCallbacks {
public:
    virtual void OnReady( unsigned char Result, int Error ) = 0;
    virtual void OnLost() = 0;
    virtual void OnRead( unsigned char Result, int Error, int RequestId, char* Data, int Size ) = 0;
    virtual void OnStored( unsigned char Result, int Error, int RequestId ) = 0;
};

// clPersistentCB: the storage callbacks as functions, each of which may be missing.
class clPersistentCB : public clPersistentCallbacks,
                 public virtual clExtalloc_Override_Baseclass {
public:
    clPersistentCB();
    virtual ~clPersistentCB();

    virtual void OnReady( unsigned char Result, int Error );
    virtual void OnLost();
    virtual void OnRead( unsigned char Result, int Error, int RequestId, char* Data, int Size );
    virtual void OnStored( unsigned char Result, int Error, int RequestId );

    void ( __stdcall* ReadyCallback )( unsigned char, int );
    void ( __stdcall* LostCallback )();
    void ( __stdcall* StoredCallback )( unsigned char, int, int );
    void ( __stdcall* ReadCallback )( unsigned char, int, int, char*, int );
};

// LobbyNumberList: the numbers a member is given with, in message 0x47.
struct LobbyNumberList {
    char Name[0x21];
    unsigned short Count;
    int* Numbers;
};

// clLobbyCallbacks: what the lobby reports.
class clLobbyCallbacks {
public:
    virtual void OnLobbyLogin( unsigned char Result, int Error ) = 0;
    virtual void OnLobbyServerLeft( int ServerId ) = 0;
    virtual void OnDisconnected() = 0;
    virtual void OnCreateRoom( unsigned char Result, int Error, const char* Name, int RoomId,
        int ServerId ) = 0;
    virtual void OnJoinLobby( unsigned char Result, int Error, const char* Name, int GroupId,
        int ServerId ) = 0;
    virtual void OnJoinRoom( unsigned char Result, int Error, const char* Name, int RoomId,
        int ServerId ) = 0;
    virtual void OnRoomAdded( short Kind, const char* Name, int RoomId, int ServerId,
        int GroupId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
        const char* unk_a9, const char* Version, const char* Game, char* Info, int InfoSize,
        unsigned int MaxPlayers, unsigned int NumPlayers, unsigned int MaxVisitors, unsigned int NumVisitors, const char* Address,
        const char* LocalAddress, int Port ) = 0;
    virtual void OnLobbyAdded( short Kind, const char* Name, int GroupId, int ServerId,
        int ParentId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
        const char* unk_a9, char* Info, int InfoSize, unsigned int MaxPlayers, unsigned int NumPlayers,
        int Port ) = 0;
    virtual void OnRoomInfo( short Kind, const char* Name, int RoomId, int ServerId,
        int GroupId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
        const char* unk_a9, const char* Version, const char* Game, char* Info, int InfoSize,
        unsigned int MaxPlayers, unsigned int NumPlayers, unsigned int MaxVisitors, unsigned int NumVisitors, const char* Address,
        const char* LocalAddress, int Port ) = 0;
    virtual void OnLobbyInfo( short Kind, const char* Name, int GroupId, int ServerId,
        int ParentId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
        const char* unk_a9, char* Info, int InfoSize, unsigned int MaxPlayers, unsigned int NumPlayers,
        int Port ) = 0;
    virtual void OnGetGroupInfo( unsigned char Result, int Error, int GroupId ) = 0;
    virtual void OnGroupRemoved( int GroupId, int ServerId ) = 0;
    virtual void OnPlayerJoined( const char* Name, bool bFlag, int* Groups, unsigned short Count,
        int ServerId, const char* Address, const char* LocalAddress, unsigned short unk_a7,
        char* Info, int InfoSize, bool bSingle, unsigned short Flags ) = 0;
    virtual void OnPlayerLeft( const char* Name, int GroupId, int ServerId ) = 0;
    virtual void OnStartMatch( unsigned char Result, int Error, int RoomId, int ServerId ) = 0;
    virtual void OnNewMaster( unsigned char Result, int Error, const char* Name, int RoomId,
        int ServerId ) = 0;
    virtual void OnMasterChanged( int RoomId, int ServerId, const char* Name, const char* Address,
        const char* LocalAddress ) = 0;
    virtual void OnFinishMatch( unsigned short Result, int First, int Second, int ServerId ) = 0;
    virtual void OnKicked( int RoomId, int ServerId, const char* Reason ) = 0;
    virtual void OnKickPlayer( unsigned char Result, int Error, const char* Name, int RoomId,
        int ServerId ) = 0;
    virtual void OnGetParentGroupId( unsigned char Result, int Error, int GroupId, int ServerId,
        int ParentId ) = 0;
    virtual void OnMessage2e( unsigned short Result, int First, char* Block, int BlockSize,
        int Second, int ServerId ) = 0;
    virtual void OnLeaveGroup( unsigned char Result, int Error, int GroupId, int ServerId ) = 0;
    virtual void OnGroupConfigUpdate( int RoomId, int ServerId, int Flags ) = 0;
    virtual void OnMatchStarted( int RoomId, int ServerId, int MatchId ) = 0;
    virtual void OnUpdateGroupSettings( unsigned char Result, int Error, int RoomId,
        int ServerId ) = 0;
    virtual void OnSubmitMatchResults( unsigned char Result, int Error, int MatchId ) = 0;
    virtual void OnUpdatePing( int RoomId, int ServerId, const char* Address,
        unsigned short Port ) = 0;
    virtual void OnStartGame( unsigned char Result, int Error, int RoomId, int ServerId ) = 0;
    virtual void OnGameReady( unsigned char Result, int Error, int RoomId, int ServerId ) = 0;
    virtual void OnGameStarted( int RoomId, int ServerId, char* Info, int InfoSize,
        const char* Address, const char* LocalAddress, unsigned short Port ) = 0;
    virtual void OnMemberList( int RoomId, int ServerId, const char* Name, bool bFlag ) = 0;
    virtual void OnUpdateGameInfo( unsigned char Result, int Error, int RoomId, int ServerId ) = 0;
    virtual void OnBanPlayer( unsigned char Result, int Error, int RoomId, int ServerId,
        const char* Name ) = 0;
    virtual void OnUnbanPlayer( unsigned char Result, int Error, int RoomId, int ServerId,
        const char* Name ) = 0;
    virtual void OnBannedPlayerList( int RoomId, int ServerId, const char* Name ) = 0;
    virtual void OnRoomClosed( int RoomId, int ServerId, const char* Text ) = 0;
    virtual void OnMatchReady( int RoomId, int ServerId ) = 0;
    virtual void OnWakeUp( int ServerId ) = 0;
    virtual void OnChangePlayerInfo( unsigned char Result, int Error ) = 0;
    virtual void OnPlayerInfoChanged( const char* Name, char* Info, int InfoSize ) = 0;
    virtual void OnGetPlayerGroup( const char* Name, int GroupId, int ServerId ) = 0;
    virtual void OnPlayerStatusChanged( const char* Name, unsigned short Flags ) = 0;
    virtual void OnMatchResults( int MatchId, unsigned char Result, int Error,
        LobbyNumberList* Results, int Count ) = 0;
};

// clLobbyCB: the lobby callbacks as functions, each of which may be missing.
class clLobbyCB : public clLobbyCallbacks,
                 public virtual clExtalloc_Override_Baseclass {
public:
    clLobbyCB();
    virtual ~clLobbyCB();

    virtual void OnLobbyLogin( unsigned char Result, int Error );
    virtual void OnLobbyServerLeft( int ServerId );
    virtual void OnDisconnected();
    virtual void OnCreateRoom( unsigned char Result, int Error, const char* Name, int RoomId,
        int ServerId );
    virtual void OnJoinLobby( unsigned char Result, int Error, const char* Name, int GroupId,
        int ServerId );
    virtual void OnJoinRoom( unsigned char Result, int Error, const char* Name, int RoomId,
        int ServerId );
    virtual void OnRoomAdded( short Kind, const char* Name, int RoomId, int ServerId,
        int GroupId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
        const char* unk_a9, const char* Version, const char* Game, char* Info, int InfoSize,
        unsigned int MaxPlayers, unsigned int NumPlayers, unsigned int MaxVisitors, unsigned int NumVisitors, const char* Address,
        const char* LocalAddress, int Port );
    virtual void OnLobbyAdded( short Kind, const char* Name, int GroupId, int ServerId,
        int ParentId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
        const char* unk_a9, char* Info, int InfoSize, unsigned int MaxPlayers, unsigned int NumPlayers, int Port );
    virtual void OnRoomInfo( short Kind, const char* Name, int RoomId, int ServerId,
        int GroupId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
        const char* unk_a9, const char* Version, const char* Game, char* Info, int InfoSize,
        unsigned int MaxPlayers, unsigned int NumPlayers, unsigned int MaxVisitors, unsigned int NumVisitors, const char* Address,
        const char* LocalAddress, int Port );
    virtual void OnLobbyInfo( short Kind, const char* Name, int GroupId, int ServerId,
        int ParentId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
        const char* unk_a9, char* Info, int InfoSize, unsigned int MaxPlayers, unsigned int NumPlayers, int Port );
    virtual void OnGetGroupInfo( unsigned char Result, int Error, int GroupId );
    virtual void OnGroupRemoved( int GroupId, int ServerId );
    virtual void OnPlayerJoined( const char* Name, bool bFlag, int* Groups, unsigned short Count,
        int ServerId, const char* Address, const char* LocalAddress, unsigned short unk_a7,
        char* Info, int InfoSize, bool bSingle, unsigned short Flags );
    virtual void OnPlayerLeft( const char* Name, int GroupId, int ServerId );
    virtual void OnStartMatch( unsigned char Result, int Error, int RoomId, int ServerId );
    virtual void OnNewMaster( unsigned char Result, int Error, const char* Name, int RoomId,
        int ServerId );
    virtual void OnMasterChanged( int RoomId, int ServerId, const char* Name, const char* Address,
        const char* LocalAddress );
    virtual void OnFinishMatch( unsigned short Result, int First, int Second, int ServerId );
    virtual void OnKicked( int RoomId, int ServerId, const char* Reason );
    virtual void OnKickPlayer( unsigned char Result, int Error, const char* Name, int RoomId,
        int ServerId );
    virtual void OnGetParentGroupId( unsigned char Result, int Error, int GroupId, int ServerId,
        int ParentId );
    virtual void OnMessage2e( unsigned short Result, int First, char* Block, int BlockSize,
        int Second, int ServerId );
    virtual void OnLeaveGroup( unsigned char Result, int Error, int GroupId, int ServerId );
    virtual void OnGroupConfigUpdate( int RoomId, int ServerId, int Flags );
    virtual void OnMatchStarted( int RoomId, int ServerId, int MatchId );
    virtual void OnUpdateGroupSettings( unsigned char Result, int Error, int RoomId, int ServerId );
    virtual void OnSubmitMatchResults( unsigned char Result, int Error, int MatchId );
    virtual void OnUpdatePing( int RoomId, int ServerId, const char* Address,
        unsigned short Port );
    virtual void OnStartGame( unsigned char Result, int Error, int RoomId, int ServerId );
    virtual void OnGameReady( unsigned char Result, int Error, int RoomId, int ServerId );
    virtual void OnGameStarted( int RoomId, int ServerId, char* Info, int InfoSize,
        const char* Address, const char* LocalAddress, unsigned short Port );
    virtual void OnMemberList( int RoomId, int ServerId, const char* Name, bool bFlag );
    virtual void OnUpdateGameInfo( unsigned char Result, int Error, int RoomId, int ServerId );
    virtual void OnBanPlayer( unsigned char Result, int Error, int RoomId, int ServerId,
        const char* Name );
    virtual void OnUnbanPlayer( unsigned char Result, int Error, int RoomId, int ServerId,
        const char* Name );
    virtual void OnBannedPlayerList( int RoomId, int ServerId, const char* Name );
    virtual void OnRoomClosed( int RoomId, int ServerId, const char* Text );
    virtual void OnMatchReady( int RoomId, int ServerId );
    virtual void OnWakeUp( int ServerId );
    virtual void OnChangePlayerInfo( unsigned char Result, int Error );
    virtual void OnPlayerInfoChanged( const char* Name, char* Info, int InfoSize );
    virtual void OnGetPlayerGroup( const char* Name, int GroupId, int ServerId );
    virtual void OnPlayerStatusChanged( const char* Name, unsigned short Flags );
    virtual void OnMatchResults( int MatchId, unsigned char Result, int Error,
        LobbyNumberList* Results, int Count );

    void ( __stdcall* LobbyLoginCallback )( unsigned char, int );
    void ( __stdcall* ServerLeftCallback )( int );
    void ( __stdcall* DisconnectedCallback )();
    void ( __stdcall* LobbyAddedCallback )( unsigned short, const char*, int, int, int, int,
        unsigned short, const char*, const char*, const char*, char*, int, int, int, int );
    void ( __stdcall* RoomAddedCallback )( unsigned short, const char*, int, int, int, int,
        unsigned short, const char*, const char*, const char*, const char*, const char*, char*, int,
        int, int, int, int, const char*, const char*, int );
    void ( __stdcall* LobbyInfoCallback )( unsigned short, const char*, int, int, int, int,
        unsigned short, const char*, const char*, const char*, char*, int, int, int, int );
    void ( __stdcall* RoomInfoCallback )( unsigned short, const char*, int, int, int, int,
        unsigned short, const char*, const char*, const char*, const char*, const char*, char*, int,
        int, int, int, int, const char*, const char*, int );
    void ( __stdcall* GetGroupInfoCallback )( unsigned char, int, int );
    void ( __stdcall* CreateRoomCallback )( unsigned char, int, const char*, int, int );
    void ( __stdcall* JoinLobbyCallback )( unsigned char, int, const char*, int, int );
    void ( __stdcall* JoinRoomCallback )( unsigned char, int, const char*, int, int );
    void ( __stdcall* PlayerJoinedCallback )( const char*, bool, int*, unsigned short, int,
        const char*, const char*, unsigned short, char*, int, bool, unsigned short );
    void ( __stdcall* PlayerLeftCallback )( const char*, int, int );
    void ( __stdcall* GroupRemovedCallback )( int, int );
    void ( __stdcall* StartMatchCallback )( unsigned char, int, int, int );
    void ( __stdcall* MasterChangedCallback )( int, int, const char*, const char*, const char* );
    void ( __stdcall* NewMasterCallback )( unsigned char, int, const char*, int, int );
    void ( __stdcall* FinishMatchCallback )( unsigned short, int, int, int );
    void ( __stdcall* KickPlayerCallback )( unsigned char, int, const char*, int, int );
    void ( __stdcall* KickedCallback )( int, int, const char* );
    void ( __stdcall* GetParentGroupIdCallback )( unsigned char, int, int, int, int );
    void ( __stdcall* Message2eCallback )( unsigned short, int, char*, int, int, int );
    void ( __stdcall* LeaveGroupCallback )( unsigned char, int, int, int );
    void ( __stdcall* GroupConfigUpdateCallback )( int, int, int );
    void ( __stdcall* MatchStartedCallback )( int, int, int );
    void ( __stdcall* UpdateGroupSettingsCallback )( unsigned char, int, int, int );
    void ( __stdcall* SubmitMatchResultsCallback )( unsigned char, int, int );
    void ( __stdcall* UpdatePingCallback )( int, int, const char*, unsigned short );
    void ( __stdcall* StartGameCallback )( unsigned char, int, int, int );
    void ( __stdcall* GameReadyCallback )( unsigned char, int, int, int );
    void ( __stdcall* GameStartedCallback )( int, int, char*, int, const char*, const char*,
        unsigned short );
    void ( __stdcall* MemberListCallback )( int, int, const char*, bool );
    void ( __stdcall* UpdateGameInfoCallback )( unsigned char, int, int, int );
    void ( __stdcall* BanPlayerCallback )( unsigned char, int, int, int, const char* );
    void ( __stdcall* UnbanPlayerCallback )( unsigned char, int, int, int, const char* );
    void ( __stdcall* BannedPlayerListCallback )( int, int, const char* );
    void ( __stdcall* RoomClosedCallback )( int, int, const char* );
    void ( __stdcall* MatchReadyCallback )( int, int );
    void ( __stdcall* WakeUpCallback )( int );
    void ( __stdcall* ChangePlayerInfoCallback )( unsigned char, int );
    void ( __stdcall* PlayerInfoChangedCallback )( const char*, char*, int );
    void ( __stdcall* GetPlayerGroupCallback )( const char*, int, int );
    void ( __stdcall* PlayerStatusChangedCallback )( const char*, unsigned short );
    void ( __stdcall* MatchResultsCallback )( int, unsigned char, int, LobbyNumberList*, int );
};

#endif
