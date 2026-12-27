// client_callbacks.cpp -- the ubi.com library's calls back into the game
//
// clFriendsCB, clLadderQueryCB, clPersistentCB and clLobbyCB implement the callback interfaces with
// one optional function for each method: a method passes its arguments on when the function was
// given. The class names and their bases come from the type information, the others follow the
// messages they tell of.

#include "ubi_callbacks.h"
#include "text_stl.h"
#include "empty_text.h"

#include <string.h>

namespace _STL {
    // FAKEMATCH: the original is the header's template, which gets the tag for __copy_aux from
    // _BothPtrType. The program makes the tag in place here.
    template <>
    inline char* uninitialized_copy( char* First, char* Last, char* Result )
    {
        return __copy_aux( First, Last, Result, __true_type() );
    }
}

typedef _STL::_Rb_tree<clDataText, clDataText, _STL::_Identity<clDataText>,
    _STL::less<clDataText>, ExtAlloc::Allocator<clDataText> > NameTree;

// Scaffolding for the containers' members: the compiler reaches the node's function through the
// insertion in the second, after it has copied a text for the first.
void AddText(
    ExtAlloc::map<int, clDataText>& Texts, const _STL::pair<const int, clDataText>& Text )
{
    Texts.insert( Text );
}

void AddName( NameTree& Names, const char* Text )
{
    clDataText Name( Text );

    Names.insert_unique( Name );
}

// clFriendsCB::clFriendsCB: no function is given yet.
clFriendsCB::clFriendsCB()
{
    LoginFriendsCallback = 0;
    AddFriendCallback = 0;
    DelFriendCallback = 0;
    AddIgnoreFriendCallback = 0;
    DelIgnoreFriendCallback = 0;
    IgnoreListCallback = 0;
    IgnoreFriendCallback = 0;
    PagerCallback = 0;
    PagePlayerCallback = 0;
    PeerMsgCallback = 0;
    PeerPlayerCallback = 0;
    ChangeFriendCallback = 0;
    StatusChangeCallback = 0;
    UpdateFriendCallback = 0;
    SearchPlayerCallback = 0;
    Message98Callback = 0;
}

// clFriendsCB::~clFriendsCB: nothing of its own to release.
clFriendsCB::~clFriendsCB()
{
}

// clFriendsCB::OnLoginFriends
void clFriendsCB::OnLoginFriends( unsigned char Result, int Error )
{
    if ( LoginFriendsCallback != 0 ) {
        LoginFriendsCallback( Result, Error );
    }
}

// clFriendsCB::OnAddFriend
void clFriendsCB::OnAddFriend( unsigned char Result, int Error, const char* Name )
{
    if ( AddFriendCallback != 0 ) {
        AddFriendCallback( Result, Error, Name );
    }
}

// clFriendsCB::OnDelFriend
void clFriendsCB::OnDelFriend( unsigned char Result, int Error, const char* Name )
{
    if ( DelFriendCallback != 0 ) {
        DelFriendCallback( Result, Error, Name );
    }
}

// clFriendsCB::OnAddIgnoreFriend
void clFriendsCB::OnAddIgnoreFriend( int Status, const char* Name )
{
    if ( AddIgnoreFriendCallback != 0 ) {
        AddIgnoreFriendCallback( Status, Name );
    }
}

// clFriendsCB::OnDelIgnoreFriend
void clFriendsCB::OnDelIgnoreFriend( int Status, const char* Name )
{
    if ( DelIgnoreFriendCallback != 0 ) {
        DelIgnoreFriendCallback( Status, Name );
    }
}

// clFriendsCB::OnIgnoreList
void clFriendsCB::OnIgnoreList( int Status )
{
    if ( IgnoreListCallback != 0 ) {
        IgnoreListCallback( Status );
    }
}

// clFriendsCB::OnIgnoreFriend
void clFriendsCB::OnIgnoreFriend( const char* Name )
{
    if ( IgnoreFriendCallback != 0 ) {
        IgnoreFriendCallback( Name );
    }
}

// clFriendsCB::OnPager
void clFriendsCB::OnPager( const char* First, const char* Second, const char* Third )
{
    if ( PagerCallback != 0 ) {
        PagerCallback( First, Second, Third );
    }
}

// clFriendsCB::OnPagePlayer
void clFriendsCB::OnPagePlayer( unsigned char Result, int Error, const char* Name )
{
    if ( PagePlayerCallback != 0 ) {
        PagePlayerCallback( Result, Error, Name );
    }
}

// clFriendsCB::OnPeerMsg
void clFriendsCB::OnPeerMsg( const char* Name, void* Info, unsigned int InfoSize )
{
    if ( PeerMsgCallback != 0 ) {
        PeerMsgCallback( Name, Info, InfoSize );
    }
}

// clFriendsCB::OnPeerPlayer
void clFriendsCB::OnPeerPlayer( unsigned char Result, int Error, const char* Name )
{
    if ( PeerPlayerCallback != 0 ) {
        PeerPlayerCallback( Result, Error, Name );
    }
}

// clFriendsCB::OnChangeFriend
void clFriendsCB::OnChangeFriend( unsigned char Result, int Error )
{
    if ( ChangeFriendCallback != 0 ) {
        ChangeFriendCallback( Result, Error );
    }
}

// clFriendsCB::OnStatusChange
void clFriendsCB::OnStatusChange( unsigned char Result, int Error )
{
    if ( StatusChangeCallback != 0 ) {
        StatusChangeCallback( Result, Error );
    }
}

// clFriendsCB::OnUpdateFriend
void clFriendsCB::OnUpdateFriend( const char* Name, int Status, const char* SecondText, int Second,
    int Third, const char* Game )
{
    if ( UpdateFriendCallback != 0 ) {
        UpdateFriendCallback( Name, Status, SecondText, Second, Third, Game );
    }
}

// clFriendsCB::OnSearchPlayer
void clFriendsCB::OnSearchPlayer( unsigned char Result, int Error, const char* Name, int Number,
    const char* SecondText )
{
    if ( SearchPlayerCallback != 0 ) {
        SearchPlayerCallback( Result, Error, Name, Number, SecondText );
    }
}

// clFriendsCB::OnMessage98
void clFriendsCB::OnMessage98( unsigned char Result, int Error, const char* First,
    const char* Second, const char* Third )
{
    if ( Message98Callback != 0 ) {
        Message98Callback( Result, Error, First, Second, Third );
    }
}

// clLoginCB::clLoginCB: no function is given yet.
clLoginCB::clLoginCB()
{
    PlayerInfoCallback = 0;
    JoinWaitModuleCallback = 0;
    LoginCallback = 0;
    LoginWaitModuleCallback = 0;
    SystemPageCallback = 0;
    RouterLostCallback = 0;
    NewUserRequestCallback = 0;
    ModifyUserCallback = 0;
    MessageOfTheDayCallback = 0;
}

// clLoginCB::~clLoginCB: nothing of its own to release.
clLoginCB::~clLoginCB()
{
}

// clLoginCB::OnPlayerInfo
void clLoginCB::OnPlayerInfo( unsigned char Result, const char* First, const char* Second,
    const char* Third, const char* Fourth, const char* Fifth, const char* Sixth,
    const char* Seventh, int Error )
{
    if ( PlayerInfoCallback != 0 ) {
        PlayerInfoCallback( Result, First, Second, Third, Fourth, Fifth, Sixth, Seventh, Error );
    }
}

// clLoginCB::OnJoinWaitModule
void clLoginCB::OnJoinWaitModule( unsigned char Result, const char* Address, unsigned char Flag,
    int Error )
{
    if ( JoinWaitModuleCallback != 0 ) {
        JoinWaitModuleCallback( Result, Address, Flag, Error );
    }
}

// clLoginCB::OnLogin
void clLoginCB::OnLogin( unsigned char Result, int Error )
{
    if ( LoginCallback != 0 ) {
        LoginCallback( Result, Error );
    }
}

// clLoginCB::OnLoginWaitModule
void clLoginCB::OnLoginWaitModule( unsigned char Result, int Error )
{
    if ( LoginWaitModuleCallback != 0 ) {
        LoginWaitModuleCallback( Result, Error );
    }
}

// clLoginCB::OnRouterLost
void clLoginCB::OnRouterLost()
{
    if ( RouterLostCallback != 0 ) {
        RouterLostCallback();
    }
}

// clLoginCB::OnNewUserRequest
void clLoginCB::OnNewUserRequest( unsigned char Result, int Error )
{
    if ( NewUserRequestCallback != 0 ) {
        NewUserRequestCallback( Result, Error );
    }
}

// clLoginCB::OnModifyUser
void clLoginCB::OnModifyUser( unsigned char Result, int Error )
{
    if ( ModifyUserCallback != 0 ) {
        ModifyUserCallback( Result, Error );
    }
}

// clLoginCB::OnMessageOfTheDay
void clLoginCB::OnMessageOfTheDay( unsigned char Result, const char* UbiText, const char* GameText,
    int Error )
{
    if ( MessageOfTheDayCallback != 0 ) {
        MessageOfTheDayCallback( Result, UbiText, GameText, Error );
    }
}

// clLadderQueryCB::clLadderQueryCB: no function is given yet.
clLadderQueryCB::clLadderQueryCB()
{
    AnswerCallback = 0;
}

// clLadderQueryCB::~clLadderQueryCB: nothing of its own to release.
clLadderQueryCB::~clLadderQueryCB()
{
}

// clLadderQueryCB::OnAnswer
void clLadderQueryCB::OnAnswer( unsigned char Result, int Error, int RequestId )
{
    if ( AnswerCallback != 0 ) {
        AnswerCallback( Result, Error, RequestId );
    }
}

// clPersistentCB::clPersistentCB: no function is given yet.
clPersistentCB::clPersistentCB()
{
    ReadyCallback = 0;
    LostCallback = 0;
    StoredCallback = 0;
    ReadCallback = 0;
}

// clPersistentCB::~clPersistentCB: nothing of its own to release.
clPersistentCB::~clPersistentCB()
{
}

// clPersistentCB::OnLost
void clPersistentCB::OnLost()
{
    if ( LostCallback != 0 ) {
        LostCallback();
    }
}

// clPersistentCB::OnReady
void clPersistentCB::OnReady( unsigned char Result, int Error )
{
    if ( ReadyCallback != 0 ) {
        ReadyCallback( Result, Error );
    }
}

// clPersistentCB::OnRead
void clPersistentCB::OnRead( unsigned char Result, int Error, int RequestId, char* Data,
    int Size )
{
    if ( ReadCallback != 0 ) {
        ReadCallback( Result, Error, RequestId, Data, Size );
    }
}

// clPersistentCB::OnStored
void clPersistentCB::OnStored( unsigned char Result, int Error, int RequestId )
{
    if ( StoredCallback != 0 ) {
        StoredCallback( Result, Error, RequestId );
    }
}

// clLobbyCB::clLobbyCB: no function is given yet. Message2eCallback is left out.
clLobbyCB::clLobbyCB()
{
    LobbyLoginCallback = 0;
    ServerLeftCallback = 0;
    DisconnectedCallback = 0;
    LobbyAddedCallback = 0;
    RoomAddedCallback = 0;
    LobbyInfoCallback = 0;
    RoomInfoCallback = 0;
    GetGroupInfoCallback = 0;
    CreateRoomCallback = 0;
    JoinRoomCallback = 0;
    JoinLobbyCallback = 0;
    PlayerJoinedCallback = 0;
    PlayerLeftCallback = 0;
    StartMatchCallback = 0;
    GroupRemovedCallback = 0;
    MasterChangedCallback = 0;
    NewMasterCallback = 0;
    FinishMatchCallback = 0;
    KickPlayerCallback = 0;
    KickedCallback = 0;
    GetParentGroupIdCallback = 0;
    LeaveGroupCallback = 0;
    GroupConfigUpdateCallback = 0;
    MatchStartedCallback = 0;
    UpdateGroupSettingsCallback = 0;
    SubmitMatchResultsCallback = 0;
    UpdatePingCallback = 0;
    StartGameCallback = 0;
    GameReadyCallback = 0;
    GameStartedCallback = 0;
    MemberListCallback = 0;
    UpdateGameInfoCallback = 0;
    BanPlayerCallback = 0;
    UnbanPlayerCallback = 0;
    BannedPlayerListCallback = 0;
    RoomClosedCallback = 0;
    MatchReadyCallback = 0;
    WakeUpCallback = 0;
    ChangePlayerInfoCallback = 0;
    PlayerInfoChangedCallback = 0;
    GetPlayerGroupCallback = 0;
    PlayerStatusChangedCallback = 0;
    MatchResultsCallback = 0;
}

// clLobbyCB::~clLobbyCB: nothing of its own to release.
clLobbyCB::~clLobbyCB()
{
}

// clLobbyCB::OnLobbyLogin
void clLobbyCB::OnLobbyLogin( unsigned char Result, int Error )
{
    if ( LobbyLoginCallback != 0 ) {
        LobbyLoginCallback( Result, Error );
    }
}

// clLobbyCB::OnCreateRoom
void clLobbyCB::OnCreateRoom( unsigned char Result, int Error, const char* Name, int RoomId,
    int ServerId )
{
    if ( CreateRoomCallback != 0 ) {
        CreateRoomCallback( Result, Error, Name, RoomId, ServerId );
    }
}

// clLobbyCB::OnJoinLobby
void clLobbyCB::OnJoinLobby( unsigned char Result, int Error, const char* Name, int GroupId,
    int ServerId )
{
    if ( JoinLobbyCallback != 0 ) {
        JoinLobbyCallback( Result, Error, Name, GroupId, ServerId );
    }
}

// clLobbyCB::OnJoinRoom
void clLobbyCB::OnJoinRoom( unsigned char Result, int Error, const char* Name, int RoomId,
    int ServerId )
{
    if ( JoinRoomCallback != 0 ) {
        JoinRoomCallback( Result, Error, Name, RoomId, ServerId );
    }
}

// clLobbyCB::OnLobbyServerLeft
void clLobbyCB::OnLobbyServerLeft( int ServerId )
{
    if ( ServerLeftCallback != 0 ) {
        ServerLeftCallback( ServerId );
    }
}

// clLobbyCB::OnDisconnected
void clLobbyCB::OnDisconnected()
{
    if ( DisconnectedCallback != 0 ) {
        DisconnectedCallback();
    }
}

// clLobbyCB::OnRoomAdded
void clLobbyCB::OnRoomAdded( short Kind, const char* Name, int RoomId, int ServerId,
    int GroupId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
    const char* unk_a9, const char* Version, const char* Game, char* Info, int InfoSize,
    unsigned int MaxPlayers, unsigned int NumPlayers, unsigned int MaxVisitors, unsigned int NumVisitors, const char* Address,
    const char* LocalAddress, int Port )
{
    if ( RoomAddedCallback != 0 ) {
        RoomAddedCallback( Kind, Name, RoomId, ServerId, GroupId, Flags, unk_a6, Host, unk_a8,
            unk_a9, Version, Game, Info, InfoSize, MaxPlayers, NumPlayers, MaxVisitors, NumVisitors,
            Address, LocalAddress, Port );
    }
}

// clLobbyCB::OnLobbyAdded
void clLobbyCB::OnLobbyAdded( short Kind, const char* Name, int GroupId, int ServerId,
    int ParentId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
    const char* unk_a9, char* Info, int InfoSize, unsigned int MaxPlayers, unsigned int NumPlayers, int Port )
{ if ( LobbyAddedCallback != 0 ) { LobbyAddedCallback( Kind, Name, GroupId, ServerId, ParentId,
    Flags, unk_a6, Host, unk_a8, unk_a9, Info, InfoSize, MaxPlayers, NumPlayers, Port ); }
}

// clLobbyCB::OnRoomInfo
void clLobbyCB::OnRoomInfo( short Kind, const char* Name, int RoomId, int ServerId,
    int GroupId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
    const char* unk_a9, const char* Version, const char* Game, char* Info, int InfoSize,
    unsigned int MaxPlayers, unsigned int NumPlayers, unsigned int MaxVisitors, unsigned int NumVisitors, const char* Address,
    const char* LocalAddress, int Port )
{
    if ( RoomInfoCallback != 0 ) {
        RoomInfoCallback( Kind, Name, RoomId, ServerId, GroupId, Flags, unk_a6, Host, unk_a8,
            unk_a9, Version, Game, Info, InfoSize, MaxPlayers, NumPlayers, MaxVisitors, NumVisitors,
            Address, LocalAddress, Port );
    }
}

// clLobbyCB::OnLobbyInfo
void clLobbyCB::OnLobbyInfo( short Kind, const char* Name, int GroupId, int ServerId,
    int ParentId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
    const char* unk_a9, char* Info, int InfoSize, unsigned int MaxPlayers, unsigned int NumPlayers, int Port )
{ if ( LobbyInfoCallback != 0 ) { LobbyInfoCallback( Kind, Name, GroupId, ServerId, ParentId,
    Flags, unk_a6, Host, unk_a8, unk_a9, Info, InfoSize, MaxPlayers, NumPlayers, Port ); }
}

// clLobbyCB::OnGetGroupInfo
void clLobbyCB::OnGetGroupInfo( unsigned char Result, int Error, int GroupId )
{
    if ( GetGroupInfoCallback != 0 ) {
        GetGroupInfoCallback( Result, Error, GroupId );
    }
}

// clLobbyCB::OnPlayerJoined
void clLobbyCB::OnPlayerJoined( const char* Name, bool bFlag, int* Groups, unsigned short Count,
    int ServerId, const char* Address, const char* LocalAddress, unsigned short unk_a7, char* Info,
    int InfoSize, bool bSingle, unsigned short Flags )
{
    if ( PlayerJoinedCallback != 0 ) {
        PlayerJoinedCallback( Name, bFlag, Groups, Count, ServerId, Address, LocalAddress, unk_a7,
            Info, InfoSize, bSingle, Flags );
    }
}

// clLobbyCB::OnPlayerLeft
void clLobbyCB::OnPlayerLeft( const char* Name, int GroupId, int ServerId )
{
    if ( PlayerLeftCallback != 0 ) {
        PlayerLeftCallback( Name, GroupId, ServerId );
    }
}

// clLobbyCB::OnGroupRemoved
void clLobbyCB::OnGroupRemoved( int GroupId, int ServerId )
{
    if ( GroupRemovedCallback != 0 ) {
        GroupRemovedCallback( GroupId, ServerId );
    }
}

// clLobbyCB::OnStartMatch
void clLobbyCB::OnStartMatch( unsigned char Result, int Error, int RoomId, int ServerId )
{
    if ( StartMatchCallback != 0 ) {
        StartMatchCallback( Result, Error, RoomId, ServerId );
    }
}

// clLobbyCB::OnMasterChanged
void clLobbyCB::OnMasterChanged( int RoomId, int ServerId, const char* Name, const char* Address,
    const char* LocalAddress )
{
    if ( MasterChangedCallback != 0 ) {
        MasterChangedCallback( RoomId, ServerId, Name, Address, LocalAddress );
    }
}

// clLobbyCB::OnNewMaster
void clLobbyCB::OnNewMaster( unsigned char Result, int Error, const char* Name, int RoomId,
    int ServerId )
{
    if ( NewMasterCallback != 0 ) {
        NewMasterCallback( Result, Error, Name, RoomId, ServerId );
    }
}

// clLobbyCB::OnFinishMatch
void clLobbyCB::OnFinishMatch( unsigned short Result, int First, int Second, int ServerId )
{
    if ( FinishMatchCallback != 0 ) {
        FinishMatchCallback( Result, First, Second, ServerId );
    }
}

// clLobbyCB::OnKickPlayer
void clLobbyCB::OnKickPlayer( unsigned char Result, int Error, const char* Name, int RoomId,
    int ServerId )
{
    if ( KickPlayerCallback != 0 ) {
        KickPlayerCallback( Result, Error, Name, RoomId, ServerId );
    }
}

// clLobbyCB::OnKicked
void clLobbyCB::OnKicked( int RoomId, int ServerId, const char* Reason )
{
    if ( KickedCallback != 0 ) {
        KickedCallback( RoomId, ServerId, Reason );
    }
}

// clLobbyCB::OnGetParentGroupId
void clLobbyCB::OnGetParentGroupId( unsigned char Result, int Error, int GroupId, int ServerId,
    int ParentId )
{
    if ( GetParentGroupIdCallback != 0 ) {
        GetParentGroupIdCallback( Result, Error, GroupId, ServerId, ParentId );
    }
}

// clLobbyCB::OnMessage2e
void clLobbyCB::OnMessage2e( unsigned short Result, int First, char* Block, int BlockSize,
    int Second, int ServerId )
{
    if ( Message2eCallback != 0 ) {
        Message2eCallback( Result, First, Block, BlockSize, Second, ServerId );
    }
}

// clLobbyCB::OnLeaveGroup
void clLobbyCB::OnLeaveGroup( unsigned char Result, int Error, int GroupId, int ServerId )
{
    if ( LeaveGroupCallback != 0 ) {
        LeaveGroupCallback( Result, Error, GroupId, ServerId );
    }
}

// clLobbyCB::OnGroupConfigUpdate
void clLobbyCB::OnGroupConfigUpdate( int RoomId, int ServerId, int Flags )
{
    if ( GroupConfigUpdateCallback != 0 ) {
        GroupConfigUpdateCallback( RoomId, ServerId, Flags );
    }
}

// clLobbyCB::OnMatchStarted
void clLobbyCB::OnMatchStarted( int RoomId, int ServerId, int MatchId )
{
    if ( MatchStartedCallback != 0 ) {
        MatchStartedCallback( RoomId, ServerId, MatchId );
    }
}

// clLobbyCB::OnUpdateGroupSettings
void clLobbyCB::OnUpdateGroupSettings( unsigned char Result, int Error, int RoomId, int ServerId )
{
    if ( UpdateGroupSettingsCallback != 0 ) {
        UpdateGroupSettingsCallback( Result, Error, RoomId, ServerId );
    }
}

// clLobbyCB::OnSubmitMatchResults
void clLobbyCB::OnSubmitMatchResults( unsigned char Result, int Error, int MatchId )
{
    if ( SubmitMatchResultsCallback != 0 ) {
        SubmitMatchResultsCallback( Result, Error, MatchId );
    }
}

// clLobbyCB::OnUpdatePing
void clLobbyCB::OnUpdatePing( int RoomId, int ServerId, const char* Address,
        unsigned short Port )
{
    if ( UpdatePingCallback != 0 ) {
        UpdatePingCallback( RoomId, ServerId, Address, Port );
    }
}

// clLobbyCB::OnStartGame
void clLobbyCB::OnStartGame( unsigned char Result, int Error, int RoomId, int ServerId )
{
    if ( StartGameCallback != 0 ) {
        StartGameCallback( Result, Error, RoomId, ServerId );
    }
}

// clLobbyCB::OnGameReady
void clLobbyCB::OnGameReady( unsigned char Result, int Error, int RoomId, int ServerId )
{
    if ( GameReadyCallback != 0 ) {
        GameReadyCallback( Result, Error, RoomId, ServerId );
    }
}

// clLobbyCB::OnGameStarted
void clLobbyCB::OnGameStarted( int RoomId, int ServerId, char* Info, int InfoSize,
    const char* Address, const char* LocalAddress, unsigned short Port )
{
    if ( GameStartedCallback != 0 ) {
        GameStartedCallback( RoomId, ServerId, Info, InfoSize, Address, LocalAddress, Port );
    }
}

// clLobbyCB::OnMemberList
void clLobbyCB::OnMemberList( int RoomId, int ServerId, const char* Name, bool bFlag )
{
    if ( MemberListCallback != 0 ) {
        MemberListCallback( RoomId, ServerId, Name, bFlag );
    }
}

// clLobbyCB::OnUpdateGameInfo
void clLobbyCB::OnUpdateGameInfo( unsigned char Result, int Error, int RoomId, int ServerId )
{
    if ( UpdateGameInfoCallback != 0 ) {
        UpdateGameInfoCallback( Result, Error, RoomId, ServerId );
    }
}

// clLobbyCB::OnBanPlayer
void clLobbyCB::OnBanPlayer( unsigned char Result, int Error, int RoomId, int ServerId,
    const char* Name )
{
    if ( BanPlayerCallback != 0 ) {
        BanPlayerCallback( Result, Error, RoomId, ServerId, Name );
    }
}

// clLobbyCB::OnUnbanPlayer
void clLobbyCB::OnUnbanPlayer( unsigned char Result, int Error, int RoomId, int ServerId,
    const char* Name )
{
    if ( UnbanPlayerCallback != 0 ) {
        UnbanPlayerCallback( Result, Error, RoomId, ServerId, Name );
    }
}

// clLobbyCB::OnBannedPlayerList
void clLobbyCB::OnBannedPlayerList( int RoomId, int ServerId, const char* Name )
{
    if ( BannedPlayerListCallback != 0 ) {
        BannedPlayerListCallback( RoomId, ServerId, Name );
    }
}

// clLobbyCB::OnRoomClosed
void clLobbyCB::OnRoomClosed( int RoomId, int ServerId, const char* Text )
{
    if ( RoomClosedCallback != 0 ) {
        RoomClosedCallback( RoomId, ServerId, Text );
    }
}

// clLobbyCB::OnMatchReady
void clLobbyCB::OnMatchReady( int RoomId, int ServerId )
{
    if ( MatchReadyCallback != 0 ) {
        MatchReadyCallback( RoomId, ServerId );
    }
}

// clLobbyCB::OnWakeUp
void clLobbyCB::OnWakeUp( int ServerId )
{
    if ( WakeUpCallback != 0 ) {
        WakeUpCallback( ServerId );
    }
}

// clLobbyCB::OnChangePlayerInfo
void clLobbyCB::OnChangePlayerInfo( unsigned char Result, int Error )
{
    if ( ChangePlayerInfoCallback != 0 ) {
        ChangePlayerInfoCallback( Result, Error );
    }
}

// clLobbyCB::OnPlayerInfoChanged
void clLobbyCB::OnPlayerInfoChanged( const char* Name, char* Info, int InfoSize )
{
    if ( PlayerInfoChangedCallback != 0 ) {
        PlayerInfoChangedCallback( Name, Info, InfoSize );
    }
}

// clLobbyCB::OnGetPlayerGroup
void clLobbyCB::OnGetPlayerGroup( const char* Name, int GroupId, int ServerId )
{
    if ( GetPlayerGroupCallback != 0 ) {
        GetPlayerGroupCallback( Name, GroupId, ServerId );
    }
}

// clLobbyCB::OnPlayerStatusChanged
void clLobbyCB::OnPlayerStatusChanged( const char* Name, unsigned short Flags )
{
    if ( PlayerStatusChangedCallback != 0 ) {
        PlayerStatusChangedCallback( Name, Flags );
    }
}

// clLobbyCB::OnMatchResults
void clLobbyCB::OnMatchResults( int MatchId, unsigned char Result, int Error,
    LobbyNumberList* Results, int Count )
{
    if ( MatchResultsCallback != 0 ) {
        MatchResultsCallback( MatchId, Result, Error, Results, Count );
    }
}
