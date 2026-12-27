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
    typedef void ( __stdcall* LoginFriendsProc )( unsigned char, int );
    typedef void ( __stdcall* AddFriendProc )( unsigned char, int, const char* );
    typedef void ( __stdcall* DelFriendProc )( unsigned char, int, const char* );
    typedef void ( __stdcall* AddIgnoreFriendProc )( int, const char* );
    typedef void ( __stdcall* DelIgnoreFriendProc )( int, const char* );
    typedef void ( __stdcall* IgnoreListProc )( int );
    typedef void ( __stdcall* IgnoreFriendProc )( const char* );
    typedef void ( __stdcall* PagerProc )( const char*, const char*, const char* );
    typedef void ( __stdcall* PagePlayerProc )( unsigned char, int, const char* );
    typedef void ( __stdcall* PeerMsgProc )( const char*, void*, unsigned int );
    typedef void ( __stdcall* PeerPlayerProc )( unsigned char, int, const char* );
    typedef void ( __stdcall* ChangeFriendProc )( unsigned char, int );
    typedef void ( __stdcall* StatusChangeProc )( unsigned char, int );
    typedef void ( __stdcall* UpdateFriendProc )( const char*, int, const char*, int, int,
        const char* );
    typedef void ( __stdcall* SearchPlayerProc )( unsigned char, int, const char*, int,
        const char* );
    typedef void ( __stdcall* Message98Proc )( unsigned char, int, const char*, const char*,
        const char* );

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

    void SetLoginFriendsCallback( LoginFriendsProc Callback );
    void SetAddFriendCallback( AddFriendProc Callback );
    void SetDelFriendCallback( DelFriendProc Callback );
    void SetAddIgnoreFriendCallback( AddIgnoreFriendProc Callback );
    void SetDelIgnoreFriendCallback( DelIgnoreFriendProc Callback );
    void SetIgnoreListCallback( IgnoreListProc Callback );
    void SetIgnoreFriendCallback( IgnoreFriendProc Callback );
    void SetPagerCallback( PagerProc Callback );
    void SetPagePlayerCallback( PagePlayerProc Callback );
    void SetPeerMsgCallback( PeerMsgProc Callback );
    void SetPeerPlayerCallback( PeerPlayerProc Callback );
    void SetChangeFriendCallback( ChangeFriendProc Callback );
    void SetStatusChangeCallback( StatusChangeProc Callback );
    void SetUpdateFriendCallback( UpdateFriendProc Callback );
    void SetSearchPlayerCallback( SearchPlayerProc Callback );
    void SetMessage98Callback( Message98Proc Callback );

    LoginFriendsProc LoginFriendsCallback;
    AddFriendProc AddFriendCallback;
    DelFriendProc DelFriendCallback;
    AddIgnoreFriendProc AddIgnoreFriendCallback;
    DelIgnoreFriendProc DelIgnoreFriendCallback;
    IgnoreListProc IgnoreListCallback;
    IgnoreFriendProc IgnoreFriendCallback;
    PagerProc PagerCallback;
    PagePlayerProc PagePlayerCallback;
    PeerMsgProc PeerMsgCallback;
    PeerPlayerProc PeerPlayerCallback;
    ChangeFriendProc ChangeFriendCallback;
    StatusChangeProc StatusChangeCallback;
    UpdateFriendProc UpdateFriendCallback;
    SearchPlayerProc SearchPlayerCallback;
    Message98Proc Message98Callback;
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
    typedef void ( __stdcall* PlayerInfoProc )( unsigned char, const char*, const char*,
        const char*, const char*, const char*, const char*, const char*, int );
    typedef void ( __stdcall* JoinWaitModuleProc )( unsigned char, const char*, unsigned char,
        int );
    typedef void ( __stdcall* LoginProc )( unsigned char, int );
    typedef void ( __stdcall* LoginWaitModuleProc )( unsigned char, int );
    typedef void ( __stdcall* SystemPageProc )( int, const char* );
    typedef void ( __stdcall* RouterLostProc )();
    typedef void ( __stdcall* NewUserRequestProc )( unsigned char, int );
    typedef void ( __stdcall* ModifyUserProc )( unsigned char, int );
    typedef void ( __stdcall* MessageOfTheDayProc )( unsigned char, const char*, const char*, int );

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

    void SetPlayerInfoCallback( PlayerInfoProc Callback );
    void SetJoinWaitModuleCallback( JoinWaitModuleProc Callback );
    void SetLoginCallback( LoginProc Callback );
    void SetLoginWaitModuleCallback( LoginWaitModuleProc Callback );
    void SetSystemPageCallback( SystemPageProc Callback );
    void SetRouterLostCallback( RouterLostProc Callback );
    void SetNewUserRequestCallback( NewUserRequestProc Callback );
    void SetModifyUserCallback( ModifyUserProc Callback );
    void SetMessageOfTheDayCallback( MessageOfTheDayProc Callback );

    PlayerInfoProc PlayerInfoCallback;
    JoinWaitModuleProc JoinWaitModuleCallback;
    LoginProc LoginCallback;
    LoginWaitModuleProc LoginWaitModuleCallback;
    SystemPageProc SystemPageCallback;
    RouterLostProc RouterLostCallback;
    NewUserRequestProc NewUserRequestCallback;
    ModifyUserProc ModifyUserCallback;
    MessageOfTheDayProc MessageOfTheDayCallback;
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
    typedef void ( __stdcall* AnswerProc )( unsigned char, int, int );

    clLadderQueryCB();
    virtual ~clLadderQueryCB();

    virtual void OnAnswer( unsigned char Result, int Error, int RequestId );

    void SetAnswerCallback( AnswerProc Callback );

    AnswerProc AnswerCallback;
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
    typedef void ( __stdcall* ReadyProc )( unsigned char, int );
    typedef void ( __stdcall* LostProc )();
    typedef void ( __stdcall* StoredProc )( unsigned char, int, int );
    typedef void ( __stdcall* ReadProc )( unsigned char, int, int, char*, int );

    clPersistentCB();
    virtual ~clPersistentCB();

    virtual void OnReady( unsigned char Result, int Error );
    virtual void OnLost();
    virtual void OnRead( unsigned char Result, int Error, int RequestId, char* Data, int Size );
    virtual void OnStored( unsigned char Result, int Error, int RequestId );

    void SetReadyCallback( ReadyProc Callback );
    void SetLostCallback( LostProc Callback );
    void SetStoredCallback( StoredProc Callback );
    void SetReadCallback( ReadProc Callback );

    ReadyProc ReadyCallback;
    LostProc LostCallback;
    StoredProc StoredCallback;
    ReadProc ReadCallback;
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
    typedef void ( __stdcall* LobbyLoginProc )( unsigned char, int );
    typedef void ( __stdcall* ServerLeftProc )( int );
    typedef void ( __stdcall* DisconnectedProc )();
    typedef void ( __stdcall* LobbyAddedProc )( unsigned short, const char*, int, int, int, int,
        unsigned short, const char*, const char*, const char*, char*, int, int, int, int );
    typedef void ( __stdcall* RoomAddedProc )( unsigned short, const char*, int, int, int, int,
        unsigned short, const char*, const char*, const char*, const char*, const char*, char*, int, int, int, int, int, const char*, const char*, int );
    typedef void ( __stdcall* LobbyInfoProc )( unsigned short, const char*, int, int, int, int,
        unsigned short, const char*, const char*, const char*, char*, int, int, int, int );
    typedef void ( __stdcall* RoomInfoProc )( unsigned short, const char*, int, int, int, int,
        unsigned short, const char*, const char*, const char*, const char*, const char*, char*, int, int, int, int, int, const char*, const char*, int );
    typedef void ( __stdcall* GetGroupInfoProc )( unsigned char, int, int );
    typedef void ( __stdcall* CreateRoomProc )( unsigned char, int, const char*, int, int );
    typedef void ( __stdcall* JoinLobbyProc )( unsigned char, int, const char*, int, int );
    typedef void ( __stdcall* JoinRoomProc )( unsigned char, int, const char*, int, int );
    typedef void ( __stdcall* PlayerJoinedProc )( const char*, bool, int*, unsigned short, int,
        const char*, const char*, unsigned short, char*, int, bool, unsigned short );
    typedef void ( __stdcall* PlayerLeftProc )( const char*, int, int );
    typedef void ( __stdcall* GroupRemovedProc )( int, int );
    typedef void ( __stdcall* StartMatchProc )( unsigned char, int, int, int );
    typedef void ( __stdcall* MasterChangedProc )( int, int, const char*, const char*,
        const char* );
    typedef void ( __stdcall* NewMasterProc )( unsigned char, int, const char*, int, int );
    typedef void ( __stdcall* FinishMatchProc )( unsigned short, int, int, int );
    typedef void ( __stdcall* KickPlayerProc )( unsigned char, int, const char*, int, int );
    typedef void ( __stdcall* KickedProc )( int, int, const char* );
    typedef void ( __stdcall* GetParentGroupIdProc )( unsigned char, int, int, int, int );
    typedef void ( __stdcall* Message2eProc )( unsigned short, int, char*, int, int, int );
    typedef void ( __stdcall* LeaveGroupProc )( unsigned char, int, int, int );
    typedef void ( __stdcall* GroupConfigUpdateProc )( int, int, int );
    typedef void ( __stdcall* MatchStartedProc )( int, int, int );
    typedef void ( __stdcall* UpdateGroupSettingsProc )( unsigned char, int, int, int );
    typedef void ( __stdcall* SubmitMatchResultsProc )( unsigned char, int, int );
    typedef void ( __stdcall* UpdatePingProc )( int, int, const char*, unsigned short );
    typedef void ( __stdcall* StartGameProc )( unsigned char, int, int, int );
    typedef void ( __stdcall* GameReadyProc )( unsigned char, int, int, int );
    typedef void ( __stdcall* GameStartedProc )( int, int, char*, int, const char*, const char*,
        unsigned short );
    typedef void ( __stdcall* MemberListProc )( int, int, const char*, bool );
    typedef void ( __stdcall* UpdateGameInfoProc )( unsigned char, int, int, int );
    typedef void ( __stdcall* BanPlayerProc )( unsigned char, int, int, int, const char* );
    typedef void ( __stdcall* UnbanPlayerProc )( unsigned char, int, int, int, const char* );
    typedef void ( __stdcall* BannedPlayerListProc )( int, int, const char* );
    typedef void ( __stdcall* RoomClosedProc )( int, int, const char* );
    typedef void ( __stdcall* MatchReadyProc )( int, int );
    typedef void ( __stdcall* WakeUpProc )( int );
    typedef void ( __stdcall* ChangePlayerInfoProc )( unsigned char, int );
    typedef void ( __stdcall* PlayerInfoChangedProc )( const char*, char*, int );
    typedef void ( __stdcall* GetPlayerGroupProc )( const char*, int, int );
    typedef void ( __stdcall* PlayerStatusChangedProc )( const char*, unsigned short );
    typedef void ( __stdcall* MatchResultsProc )( int, unsigned char, int, LobbyNumberList*, int );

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

    void SetLobbyLoginCallback( LobbyLoginProc Callback );
    void SetServerLeftCallback( ServerLeftProc Callback );
    void SetDisconnectedCallback( DisconnectedProc Callback );
    void SetLobbyAddedCallback( LobbyAddedProc Callback );
    void SetRoomAddedCallback( RoomAddedProc Callback );
    void SetLobbyInfoCallback( LobbyInfoProc Callback );
    void SetRoomInfoCallback( RoomInfoProc Callback );
    void SetGetGroupInfoCallback( GetGroupInfoProc Callback );
    void SetCreateRoomCallback( CreateRoomProc Callback );
    void SetJoinLobbyCallback( JoinLobbyProc Callback );
    void SetJoinRoomCallback( JoinRoomProc Callback );
    void SetPlayerJoinedCallback( PlayerJoinedProc Callback );
    void SetPlayerLeftCallback( PlayerLeftProc Callback );
    void SetGroupRemovedCallback( GroupRemovedProc Callback );
    void SetStartMatchCallback( StartMatchProc Callback );
    void SetMasterChangedCallback( MasterChangedProc Callback );
    void SetNewMasterCallback( NewMasterProc Callback );
    void SetFinishMatchCallback( FinishMatchProc Callback );
    void SetKickPlayerCallback( KickPlayerProc Callback );
    void SetKickedCallback( KickedProc Callback );
    void SetGetParentGroupIdCallback( GetParentGroupIdProc Callback );
    void SetMessage2eCallback( Message2eProc Callback );
    void SetLeaveGroupCallback( LeaveGroupProc Callback );
    void SetGroupConfigUpdateCallback( GroupConfigUpdateProc Callback );
    void SetMatchStartedCallback( MatchStartedProc Callback );
    void SetUpdateGroupSettingsCallback( UpdateGroupSettingsProc Callback );
    void SetSubmitMatchResultsCallback( SubmitMatchResultsProc Callback );
    void SetUpdatePingCallback( UpdatePingProc Callback );
    void SetStartGameCallback( StartGameProc Callback );
    void SetGameReadyCallback( GameReadyProc Callback );
    void SetGameStartedCallback( GameStartedProc Callback );
    void SetMemberListCallback( MemberListProc Callback );
    void SetUpdateGameInfoCallback( UpdateGameInfoProc Callback );
    void SetBanPlayerCallback( BanPlayerProc Callback );
    void SetUnbanPlayerCallback( UnbanPlayerProc Callback );
    void SetBannedPlayerListCallback( BannedPlayerListProc Callback );
    void SetRoomClosedCallback( RoomClosedProc Callback );
    void SetMatchReadyCallback( MatchReadyProc Callback );
    void SetWakeUpCallback( WakeUpProc Callback );
    void SetChangePlayerInfoCallback( ChangePlayerInfoProc Callback );
    void SetPlayerInfoChangedCallback( PlayerInfoChangedProc Callback );
    void SetGetPlayerGroupCallback( GetPlayerGroupProc Callback );
    void SetPlayerStatusChangedCallback( PlayerStatusChangedProc Callback );
    void SetMatchResultsCallback( MatchResultsProc Callback );

    LobbyLoginProc LobbyLoginCallback;
    ServerLeftProc ServerLeftCallback;
    DisconnectedProc DisconnectedCallback;
    LobbyAddedProc LobbyAddedCallback;
    RoomAddedProc RoomAddedCallback;
    LobbyInfoProc LobbyInfoCallback;
    RoomInfoProc RoomInfoCallback;
    GetGroupInfoProc GetGroupInfoCallback;
    CreateRoomProc CreateRoomCallback;
    JoinLobbyProc JoinLobbyCallback;
    JoinRoomProc JoinRoomCallback;
    PlayerJoinedProc PlayerJoinedCallback;
    PlayerLeftProc PlayerLeftCallback;
    GroupRemovedProc GroupRemovedCallback;
    StartMatchProc StartMatchCallback;
    MasterChangedProc MasterChangedCallback;
    NewMasterProc NewMasterCallback;
    FinishMatchProc FinishMatchCallback;
    KickPlayerProc KickPlayerCallback;
    KickedProc KickedCallback;
    GetParentGroupIdProc GetParentGroupIdCallback;
    Message2eProc Message2eCallback;
    LeaveGroupProc LeaveGroupCallback;
    GroupConfigUpdateProc GroupConfigUpdateCallback;
    MatchStartedProc MatchStartedCallback;
    UpdateGroupSettingsProc UpdateGroupSettingsCallback;
    SubmitMatchResultsProc SubmitMatchResultsCallback;
    UpdatePingProc UpdatePingCallback;
    StartGameProc StartGameCallback;
    GameReadyProc GameReadyCallback;
    GameStartedProc GameStartedCallback;
    MemberListProc MemberListCallback;
    UpdateGameInfoProc UpdateGameInfoCallback;
    BanPlayerProc BanPlayerCallback;
    UnbanPlayerProc UnbanPlayerCallback;
    BannedPlayerListProc BannedPlayerListCallback;
    RoomClosedProc RoomClosedCallback;
    MatchReadyProc MatchReadyCallback;
    WakeUpProc WakeUpCallback;
    ChangePlayerInfoProc ChangePlayerInfoCallback;
    PlayerInfoChangedProc PlayerInfoChangedCallback;
    GetPlayerGroupProc GetPlayerGroupCallback;
    PlayerStatusChangedProc PlayerStatusChangedCallback;
    MatchResultsProc MatchResultsCallback;
};

#endif
