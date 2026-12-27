// client_messages.cpp -- the clients behind clGLClient: receiving and handing out messages
//
// The names are invented, see ubi/clients.h.

#include "clients.h"

// UbiClients::UbiClients
UbiClients::UbiClients()
{
    Router = 0;
    bRouterConnected = false;
    bServicesConnected = false;
    memset( Name, 0, sizeof( Name ) );
    memset( LocalAddress, 0, sizeof( LocalAddress ) );
    memset( LocalNetmask, 0, sizeof( LocalNetmask ) );
    AccountMessages = new CMsgQueue;
    Accounts = new AccountClient;
    Friends = new FriendsClient;
    Lobby = new LobbyClient;
    MatchResults = 0;
    GetLocalAddress( LocalAddress, LocalNetmask, 0, 0 );
    Services = new ServiceClient;
    Handler = new CProxyHandler;
    Clients = this;
    unk_1a4 = 0;
    bLobbyConnected = false;
}

// UbiClients::~UbiClients
UbiClients::~UbiClients()
{
    if ( Router != 0 ) {
        delete Router;
        Router = 0;
    }
    if ( AccountMessages != 0 ) {
        delete AccountMessages;
        AccountMessages = 0;
    }
    if ( Accounts != 0 ) {
        delete Accounts;
        Accounts = 0;
    }
    if ( Friends != 0 ) {
        delete Friends;
        Friends = 0;
    }
    if ( Lobby != 0 ) {
        delete Lobby;
        Lobby = 0;
    }
    if ( MatchResults != 0 ) {
        delete MatchResults;
        MatchResults = 0;
    }
    if ( Handler != 0 ) {
        delete Handler;
        Handler = 0;
    }
    if ( Services != 0 ) {
        delete Services;
        Services = 0;
    }
}

// CProxyHandler::OnMessage: passes the answer to a request on as a message.
void CProxyHandler::OnMessage( unsigned short, unsigned short MessageType, unsigned int RequestId,
    clDataList* Data )
{
    unsigned char Result = 0;
    clDataList Reply;
    clDataList Request;
    clDataList Values;

    Data->GetNumber( &Result, 0 );
    if ( Result != MESSAGE_SUCCESS && Result != MESSAGE_FAILURE ) {
        return;
    }
    Data->GetList( &Values, 1 );
    Request.Add( (int)MessageType );
    Request.Add( Values );
    Request.Add( RequestId );
    Reply.Add( (int)Result );
    Reply.Add( Request );
    Clients->AddServiceMessage( new CCurMessage( MESSAGE_SERVICE, &Reply, 0 ) );
}

// UbiClients::AddServiceMessage
void UbiClients::AddServiceMessage( CCurMessage* Message )
{
    if ( Message != 0 ) {
        ServiceMessages.Add( Message );
    }
}

// UbiClients::GetMessageType: the number of the message inside a message; that of a success or
// a failure is the number of the request it answers.
int UbiClients::GetMessageType( const CCurMessage* Message )
{
    int Type = 0;
    int Number = 0;
    clDataList Values;

    Message->Data->GetNumber( &Type, 0 );
    if ( Type >= MESSAGE_SUCCESS && Type <= MESSAGE_FAILURE ) {
        Message->Data->GetList( &Values, 1 );
        Values.GetNumber( &Number, 0 );
    } else {
        Number = Type;
    }
    return Number;
}

// UbiClients::CheckConnections: tells the clients when a connection is gone.
void UbiClients::CheckConnections()
{
    if ( bRouterConnected && !Router->Update() ) {
        Accounts->OnRouterLost();
        bRouterConnected = false;
        delete Router;
        Router = 0;
        Accounts->ClearConnection();
        Friends->ClearConnection();
        if ( bLobbyConnected ) {
            Lobby->OnRouterLost();
        }
        if ( bServicesConnected ) {
            Services->OnRouterLost();
        }
    }
    if ( !Lobby->IsConnected() && Lobby->bConnected ) {
        Lobby->OnConnectionLost();
    }
}

// UbiClients::Receive: puts what one connection received into the queues of its clients.
void UbiClients::Receive( int From, unsigned int Limit )
{
    CCurMessage* Message;
    unsigned int Elapsed;

    GetElapsedTime();
    Elapsed = 0;
    switch ( From ) {
    case FromServices:
        if ( bServicesConnected ) {
            while ( ( Message = Services->GetMessage() ) != 0 ) {
                OnServiceMessage( Message );
                Elapsed += GetElapsedTime();
                if ( Elapsed > Limit ) {
                    break;
                }
            }
        }
        break;
    case FromLobby:
        if ( bLobbyConnected ) {
            while ( ( Message = Lobby->GetMessage() ) != 0 ) {
                OnLobbyMessage( Message );
                Elapsed += GetElapsedTime();
                if ( Elapsed > Limit ) {
                    break;
                }
            }
        }
        break;
    case FromRouter:
        if ( bRouterConnected ) {
            while ( ( Message = Router->GetMessage() ) != 0 ) {
                OnRouterMessage( Message );
                Elapsed += GetElapsedTime();
                if ( Elapsed > Limit ) {
                    break;
                }
            }
        }
        break;
    }
}

// UbiClients::OnRouterMessage: puts a message into the queue of the client it is for.
void UbiClients::OnRouterMessage( CCurMessage* Message )
{
    if ( Message == 0 ) {
        return;
    }

    unsigned char Kind = 0;
    int Error = 0;
    int Type;

    if ( Message->Type >= MESSAGE_SUCCESS && Message->Type <= MESSAGE_FAILURE ) {
        Message->Data->GetBytes( &Kind, 1, 0 );
        Type = Kind;
    } else {
        Type = Message->Type;
    }
    switch ( Type ) {
    case MESSAGE_NEW_USER_REQUEST:
    case MESSAGE_PLAYER_INFO:
    case MESSAGE_LOGIN_WAIT_MODULE:
    case MESSAGE_JOIN_WAIT_MODULE:
    case MESSAGE_MODIFY_USER:
    case MESSAGE_LOGIN:
    case MESSAGE_SYSTEM_PAGE:
    case MESSAGE_OF_THE_DAY:
        AccountMessages->Add( Message );
        break;
    case MESSAGE_SEARCH_PLAYER:
    case MESSAGE_UPDATE_FRIEND:
    case MESSAGE_ADD_FRIEND:
    case MESSAGE_DEL_FRIEND:
    case MESSAGE_LOGIN_FRIENDS:
    case MESSAGE_ADD_IGNORE_FRIEND:
    case MESSAGE_DEL_IGNORE_FRIEND:
    case MESSAGE_STATUS_CHANGE:
    case MESSAGE_IGNORE_LIST:
    case MESSAGE_IGNORE_FRIEND:
    case MESSAGE_PAGE_PLAYER:
    case MESSAGE_PEER_MSG:
    case MESSAGE_PEER_PLAYER:
    case MESSAGE_PAGER:
    case MESSAGE_CHANGE_FRIEND:
    case 0x98:
        FriendsMessages.Add( Message );
        break;
    case MESSAGE_LOBBY:
        switch ( (unsigned short)GetMessageType( Message ) ) {
        default:
            if ( bLobbyConnected ) {
                LobbyMessages.Add( Message );
            }
            break;
        case LOBBY_SERVER_REMOVED:
            if ( bLobbyConnected ) {
                LobbyMessages.Add( Message );
                Lobby->OnServerRemoved();
            }
            break;
        case LOBBY_JOIN_LOBBY_SERVER:
            if ( bLobbyConnected ) {
                LobbyMessages.Add( Message );
                Lobby->ReadJoinLobbyServer( &Kind, &Error );
            }
            break;
        }
        break;
    case MESSAGE_SERVICE:
        switch ( (unsigned short)GetMessageType( Message ) ) {
        default:
            if ( bServicesConnected ) {
                ServiceMessages.Add( Message );
            }
            break;
        case 2:
            if ( bServicesConnected ) {
                ServiceMessages.Add( Message );
                Services->OnMessage02( &Kind, &Error );
            }
            break;
        case 1:
            if ( bServicesConnected ) {
                ServiceMessages.Add( Message );
                Services->OnMessage01( &Kind, &Error );
            }
            break;
        }
        break;
    default:
        delete Message;
        break;
    }
}

// UbiClients::OnLobbyMessage
void UbiClients::OnLobbyMessage( CCurMessage* Message )
{
    if ( Message == 0 ) {
        return;
    }
    if ( GetMessageType( Message ) != LOBBY_SERVER_LOGIN ) {
        LobbyMessages.Add( Message );
    } else {
        LobbyMessages.Add( Message );
        Lobby->OnLobbyServerLogin();
    }
}

// UbiClients::OnServiceMessage: the bytes show that the type is tested and that the message is
// added either way; which type the test names is lost.
void UbiClients::OnServiceMessage( CCurMessage* Message )
{
    if ( Message == 0 ) {
        return;
    }
    if ( GetMessageType( Message ) != 0 ) {
        ServiceMessages.Add( Message );
    } else {
        ServiceMessages.Add( Message );
    }
}

// UbiClients::SetLoginCallbacks
bool UbiClients::SetLoginCallbacks( clLoginCallbacks* Callbacks )
{
    Accounts->SetCallbacks( static_cast<clLoginCB*>( Callbacks ) );
    return true;
}

// UbiClients::TickAccounts: receives from the router and hands out what is for the account.
bool UbiClients::TickAccounts( unsigned int Limit, unsigned int DispatchLimit )
{
    unsigned int Elapsed;
    unsigned short Type;

    CheckConnections();
    if ( !bRouterConnected ) {
        return false;
    }
    Receive( FromRouter, Limit );
    GetElapsedTime();
    Elapsed = 0;
    while ( ( Type = AccountMessages->GetFirstType() ) != 0 ) {
        switch ( Type ) {
        case MESSAGE_PLAYER_INFO:
            Accounts->OnPlayerInfo();
            break;
        case MESSAGE_JOIN_WAIT_MODULE:
            Accounts->OnJoinWaitModule();
            break;
        case MESSAGE_LOGIN:
            Accounts->OnLogin();
            break;
        case MESSAGE_LOGIN_WAIT_MODULE:
            Accounts->OnLoginWaitModule();
            break;
        case MESSAGE_SYSTEM_PAGE:
            Accounts->OnSystemPage();
            break;
        case MESSAGE_NEW_USER_REQUEST:
            Accounts->OnNewUserRequest();
            break;
        case MESSAGE_MODIFY_USER:
            Accounts->OnModifyUser();
        case MESSAGE_OF_THE_DAY:
            Accounts->OnMessageOfTheDay();
        default:
            delete AccountMessages->Take( Type );
            break;
        }
        Elapsed += GetElapsedTime();
        if ( Elapsed > DispatchLimit ) {
            break;
        }
    }
    return true;
}

// UbiClients::OpenRouter: connects to the router, or logs on again over the same connection.
bool UbiClients::OpenRouter( const char* Address, int Port )
{
    if ( Router != 0 ) {
        return Accounts->Open( Address, Port );
    }
    Router = new CConnection;
    Accounts->SetConnection( Router, AccountMessages );
    bRouterConnected = Accounts->Open( Address, Port );
    if ( !bRouterConnected ) {
        delete Router;
        Router = 0;
        Accounts->ClearConnection();
    }
    return bRouterConnected;
}

// UbiClients::CloseRouter: ends the connection to the router, if there is one.
bool UbiClients::CloseRouter()
{
    if ( !bRouterConnected ) {
        return false;
    }
    Accounts->ClearConnection();
    return true;
}

// UbiClients::SendLogin: logs on, and keeps the name, the password and the version.
bool UbiClients::SendLogin( const char* InName, const char* InPassword, const char* InVersion,
    bool bFlag )
{
    strncpy( Name, InName, 0xf );
    strncpy( Password, InPassword, 0x10 );
    strncpy( Version, InVersion, 0x20 );
    return Accounts->SendLogin( InName, InPassword, InVersion, bFlag );
}

// UbiClients::SendLoginWaitModule
bool UbiClients::SendLoginWaitModule( const char* InName )
{
    strncpy( Name, InName, 0x10 );
    return Accounts->SendLoginWaitModule( InName );
}

// UbiClients::SetFriendsCallbacks
bool UbiClients::SetFriendsCallbacks( clFriendsCallbacks* Callbacks )
{
    Friends->SetCallbacks( static_cast<clFriendsCB*>( Callbacks ) );
    return true;
}

// UbiClients::TickQueries: receives from the router and hands out the answers to queries.
bool UbiClients::TickQueries( unsigned int Limit, unsigned int DispatchLimit )
{
    unsigned int Elapsed;
    unsigned short Type;

    CheckConnections();
    if ( !bRouterConnected ) {
        return false;
    }
    Receive( FromRouter, Limit );
    GetElapsedTime();
    Elapsed = 0;
    while ( ( Type = FriendsMessages.GetFirstType() ) != 0 ) {
        switch ( Type ) {
        case MESSAGE_LOGIN_FRIENDS:
            Friends->OnLoginFriends();
            break;
        case MESSAGE_ADD_FRIEND:
            Friends->OnAddFriend();
            break;
        case MESSAGE_DEL_FRIEND:
            Friends->OnDelFriend();
            break;
        case MESSAGE_ADD_IGNORE_FRIEND:
            Friends->OnAddIgnoreFriend();
            break;
        case MESSAGE_DEL_IGNORE_FRIEND:
            Friends->OnDelIgnoreFriend();
            break;
        case MESSAGE_IGNORE_LIST:
            Friends->OnIgnoreList();
            break;
        case MESSAGE_IGNORE_FRIEND:
            Friends->OnIgnoreFriend();
            break;
        case MESSAGE_PAGER:
            Friends->OnPager();
            break;
        case MESSAGE_PAGE_PLAYER:
            Friends->OnPagePlayer();
            break;
        case MESSAGE_PEER_MSG:
            Friends->OnPeerMsg();
            break;
        case MESSAGE_PEER_PLAYER:
            Friends->OnPeerPlayer();
            break;
        case MESSAGE_CHANGE_FRIEND:
            Friends->OnChangeFriend();
            break;
        case MESSAGE_STATUS_CHANGE:
            Friends->OnStatusChange();
            break;
        case MESSAGE_UPDATE_FRIEND:
            Friends->OnUpdateFriend();
            break;
        case MESSAGE_SEARCH_PLAYER:
            Friends->OnSearchPlayer();
            break;
        case 0x98:
            Friends->OnMessage98();
            break;
        default:
            delete FriendsMessages.Take( Type );
            break;
        }
        Elapsed += GetElapsedTime();
        if ( Elapsed > DispatchLimit ) {
            break;
        }
    }
    return true;
}

// UbiClients::SendLoginFriends
bool UbiClients::SendLoginFriends( int First, int Second )
{
    if ( !bRouterConnected || Router == 0 ) {
        return false;
    }
    FriendsMessages.Clear();
    Friends->SetConnection( Router, &FriendsMessages );
    return Friends->SendLoginFriends( First, Second );
}

// UbiClients::SendAddIgnoreFriend: asks about another player.
int UbiClients::SendAddIgnoreFriend( const char* InName )
{
    if ( !bRouterConnected ) {
        return ErrorNotConnected;
    }
    return Friends->SendAddIgnoreFriend( InName );
}

// UbiClients::SendDelIgnoreFriend: asks about another player.
int UbiClients::SendDelIgnoreFriend( const char* InName )
{
    if ( !bRouterConnected ) {
        return ErrorNotConnected;
    }
    return Friends->SendDelIgnoreFriend( InName );
}

// UbiClients::SendIgnoreList
int UbiClients::SendIgnoreList()
{
    if ( !bRouterConnected ) {
        return ErrorNotConnected;
    }
    return Friends->SendIgnoreList();
}

// UbiClients::SetLobbyCallbacks
bool UbiClients::SetLobbyCallbacks( clLobbyCallbacks* Callbacks )
{
    Lobby->SetCallbacks( static_cast<clLobbyCB*>( Callbacks ) );
    return true;
}

// UbiClients::TickLobby: receives from the lobby server and hands out what is for the lobby.
bool UbiClients::TickLobby( unsigned int Limit, unsigned int DispatchLimit )
{
    unsigned int Elapsed;
    unsigned short Type;

    if ( !bLobbyConnected ) {
        return false;
    }
    CheckConnections();
    Receive( FromLobby, Limit );
    GetElapsedTime();
    Elapsed = 0;
    while ( ( Type = LobbyMessages.GetFirstType() ) != 0 ) {
        switch ( Type ) {
        case LOBBY_LOGIN:
            Lobby->OnLobbyLogin();
            break;
        case LOBBY_SERVER_LEFT:
            Lobby->OnLobbyServerLeft();
            break;
        case LOBBY_LAST_SERVER_LEFT:
            Lobby->CheckIdle();
            if ( !Lobby->bConnected ) {
                bLobbyConnected = false;
                Lobby->CloseConnection();
                return false;
            }
            break;
        case LOBBY_JOIN_LOBBY:
            Lobby->OnJoinLobby();
            break;
        case LOBBY_JOIN_ROOM:
            Lobby->OnJoinRoom();
            break;
        case LOBBY_CREATE_ROOM:
            Lobby->OnCreateRoom();
            break;
        case LOBBY_GROUP_ADDED:
            Lobby->OnGroupAdded();
            break;
        case LOBBY_GROUP_REMOVED:
            Lobby->OnGroupRemoved();
            break;
        case LOBBY_GROUP_INFO:
            Lobby->OnGroupInfo();
            break;
        case LOBBY_GET_GROUP_INFO:
            Lobby->OnGetGroupInfo();
            break;
        case LOBBY_PLAYER_JOINED:
            Lobby->OnPlayerJoined();
            break;
        case LOBBY_PLAYER_LEFT:
            Lobby->OnPlayerLeft();
            break;
        case LOBBY_START_MATCH:
            Lobby->OnStartMatch();
            break;
        case LOBBY_NEW_MASTER:
            Lobby->OnNewMaster();
            break;
        case LOBBY_MASTER_CHANGED:
            Lobby->OnMasterChanged();
            break;
        case LOBBY_FINISH_MATCH:
            Lobby->OnFinishMatch();
            break;
        case LOBBY_KICK_PLAYER:
            Lobby->OnKickPlayer();
            break;
        case LOBBY_KICKED:
            Lobby->OnKicked();
            break;
        case LOBBY_GET_PARENT_GROUP_ID:
            Lobby->OnGetParentGroupId();
            break;
        case 0x2e:
            Lobby->OnMessage2e();
            break;
        case LOBBY_LEAVE_GROUP:
            Lobby->OnLeaveGroup();
            break;
        case LOBBY_GROUP_CONFIG_UPDATE:
            Lobby->OnGroupConfigUpdate();
            break;
        case LOBBY_MATCH_STARTED:
            Lobby->OnMatchStarted();
            break;
        case LOBBY_SUBMIT_MATCH_RESULTS:
            Lobby->OnSubmitMatchResults();
            break;
        case LOBBY_UPDATE_GROUP_SETTINGS:
            Lobby->OnUpdateGroupSettings();
            break;
        case LOBBY_UPDATE_PING:
            Lobby->OnUpdatePing();
            break;
        case LOBBY_GAME_READY:
            Lobby->OnGameReady();
            break;
        case LOBBY_GAME_STARTED:
            Lobby->OnGameStarted();
            break;
        case LOBBY_START_GAME:
            Lobby->OnStartGame();
            break;
        case LOBBY_MEMBER_LIST:
            Lobby->OnMemberList();
            break;
        case LOBBY_UPDATE_GAME_INFO:
            Lobby->OnUpdateGameInfo();
            break;
        case LOBBY_BAN_PLAYER:
            Lobby->OnBanPlayer();
            break;
        case LOBBY_UNBAN_PLAYER:
            Lobby->OnUnbanPlayer();
            break;
        case LOBBY_BANNED_PLAYER_LIST:
            Lobby->OnBannedPlayerList();
            break;
        case LOBBY_ROOM_CLOSED:
            Lobby->OnRoomClosed();
            break;
        case LOBBY_MATCH_READY:
            Lobby->OnMatchReady();
            break;
        case LOBBY_WAKE_UP:
            Lobby->OnWakeUp();
            break;
        case LOBBY_CHANGE_PLAYER_INFO:
            Lobby->OnChangePlayerInfo();
            break;
        case LOBBY_PLAYER_INFO_CHANGED:
            Lobby->OnPlayerInfoChanged();
            break;
        case LOBBY_GET_PLAYER_GROUP:
            Lobby->OnGetPlayerGroup();
            break;
        case LOBBY_PLAYER_STATUS_CHANGED:
            Lobby->OnPlayerStatusChanged();
            break;
        case LOBBY_MATCH_RESULTS:
            Lobby->OnMatchResults();
            break;
        default:
            delete LobbyMessages.Take( Type );
            break;
        }
        Elapsed += GetElapsedTime();
        if ( Elapsed > DispatchLimit ) {
            break;
        }
    }
    return true;
}

// UbiClients::OpenLobby: asks the router for the lobby servers of a game.
bool UbiClients::OpenLobby( const char* InName, signed char Flag, unsigned short LocalPort )
{
    if ( !bRouterConnected || Router == 0 ) {
        return false;
    }
    LobbyMessages.Clear();
    Lobby->CloseConnection();
    Lobby->OpenConnection( Router, &LobbyMessages, Name, LocalAddress, LocalNetmask );
    bLobbyConnected = Lobby->SendLogon( InName, Flag, LocalPort );
    unk_1a4 = 0;
    return bLobbyConnected;
}

// UbiClients::SendJoinRoom
bool UbiClients::SendJoinRoom( int RoomId, int ServerId, const char* Password, bool bFlag,
    const char* GameVersion, int Flags )
{
    return Lobby->SendJoinRoom( RoomId, ServerId, Password, bFlag, GameVersion, Flags );
}

// UbiClients::SendCreateRoom
bool UbiClients::SendCreateRoom( int GroupId, int ServerId, const char* InName, const char* Game,
    unsigned short Kind, unsigned short MaxPlayers, unsigned short MaxVisitors, const char* Info,
    int InfoSize, const char* SecondBlock, int SecondBlockSize, const char* Password,
    const char* Version, const char* GameVersion )
{
    return Lobby->SendCreateRoom( GroupId, ServerId, InName, Game, Kind, MaxPlayers, MaxVisitors,
        Info, InfoSize, SecondBlock, SecondBlockSize, Password, Version, GameVersion );
}

// UbiClients::SendUpdateGroupSettings
bool UbiClients::SendUpdateGroupSettings( int RoomId, int ServerId, signed char unk_a2,
    signed char unk_a3, signed char unk_a4, int MaxPlayers, int MaxVisitors, const char* Password,
    const void* Info, int InfoSize, const void* SecondBlock, int SecondBlockSize )
{
    return Lobby->SendUpdateGroupSettings( RoomId, ServerId, unk_a2, unk_a3, unk_a4, MaxPlayers,
        MaxVisitors, Password, Info, InfoSize, SecondBlock, SecondBlockSize );
}

// UbiClients::OpenResults: starts to collect the results of a match.
bool UbiClients::OpenResults( int Id )
{
    if ( MatchResults != 0 ) {
        return false;
    }
    MatchResults = new clMatchResults( Id );
    return true;
}

// UbiClients::SetResult: keeps one result of a player.
bool UbiClients::SetResult( const char* InName, int Key, int Value )
{
    if ( MatchResults == 0 ) {
        return false;
    }
    MatchResults->Set( InName, Key, Value );
    return true;
}

// UbiClients::SendResults: sends the results to the lobby server.
bool UbiClients::SendResults( int RoomId, int ServerId )
{
    if ( MatchResults == 0 ) {
        return false;
    }

    clDataList* Data = new clDataList;

    if ( Data == 0 ) {
        return false;
    }
    MatchResults->Store( Data );

    bool bSent = Lobby->SendSubmitMatchResults( RoomId, ServerId, Data );

    delete Data;
    return bSent;
}

// UbiClients::CloseResults: forgets the results.
bool UbiClients::CloseResults()
{
    if ( MatchResults == 0 ) {
        return false;
    }
    MatchResults->Clear();
    delete MatchResults;
    MatchResults = 0;
    return true;
}

// UbiClients::SendGameReady: with a text of its own, or with the password of the player.
bool UbiClients::SendGameReady( int RoomId, int ServerId, const void* Block, int BlockSize,
    unsigned short Kind, const char* InText )
{
    if ( InText == 0 ) {
        return Lobby->SendGameReady( RoomId, ServerId, Block, BlockSize, LocalAddress, Kind );
    }
    return Lobby->SendGameReady( RoomId, ServerId, Block, BlockSize, InText, Kind );
}

// UbiClients::TickServices: receives from the services and hands out what they answered.
bool UbiClients::TickServices( unsigned int Limit, unsigned int DispatchLimit )
{
    unsigned int Elapsed;
    unsigned short Type;

    if ( !bServicesConnected ) {
        return false;
    }
    Receive( FromServices, Limit );
    GetElapsedTime();
    Elapsed = 0;
    while ( ( Type = ServiceMessages.GetFirstType() ) != 0 ) {
        switch ( Type ) {
        case MESSAGE_LOGIN:
            Services->OnLogin();
            break;
        case MESSAGE_JOIN_WAIT_MODULE:
            Services->OnJoinWaitModule();
            break;
        case MESSAGE_LOGIN_WAIT_MODULE:
            Services->OnLoginWaitModule();
            break;
        case MESSAGE_SERVICE_LOST:
            Services->OnServiceLost();
            if ( !Services->IsProxyReady() ) {
                Services->Close();
                bServicesConnected = false;
                return false;
            }
            break;
        case MESSAGE_SERVICE_READY:
            Services->OnServiceReady();
            break;
        default:
            Services->OnMessage( Type );
            break;
        }
        Elapsed += GetElapsedTime();
        if ( Elapsed > DispatchLimit ) {
            break;
        }
    }
    return true;
}

// UbiClients::SetPersistentCallbacks
bool UbiClients::SetPersistentCallbacks( clPersistentCallbacks* Callbacks )
{
    Services->SetPersistentCallbacks( static_cast<clPersistentCB*>( Callbacks ) );
    return true;
}

// UbiClients::CloseLadders
bool UbiClients::CloseLadders()
{
    Services->CloseLadders();
    if ( !Services->IsProxyReady() ) {
        Services->Close();
    }
    return true;
}

// UbiClients::TickLadders
void UbiClients::TickLadders( unsigned int Limit, unsigned int DispatchLimit )
{
    Services->TickLadders( Limit );
    TickServices( Limit, DispatchLimit );
}

// UbiClients::AskLadder
bool UbiClients::AskLadder( const char* InName, int In2c, int In30 )
{
    if ( !bRouterConnected || Router == 0 ) {
        return false;
    }
    bServicesConnected = Services->Open( Router, &ServiceMessages, Handler, Name,
        Version );
    return Services->AskLadder( InName, In2c, In30 );
}

// UbiClients::AskPlayers
bool UbiClients::AskPlayers( const char** Names, unsigned Count, bool bExact )
{
    return Services->AskLadderPlayers( Names, Count, bExact );
}

// UbiClients::SetLadderGroup
bool UbiClients::SetLadderGroup( const char* InName, bool bFlag )
{
    return Services->SetLadderGroup( InName, bFlag );
}

// UbiClients::CloseAlgorithms
int UbiClients::CloseAlgorithms()
{
    int Result = Services->CloseAlgorithms();

    if ( !Services->IsProxyReady() ) {
        Services->Close();
    }
    return Result;
}

// UbiClients::TickAlgorithms: half of the time goes to the calls, half to what is received.
int UbiClients::TickAlgorithms( unsigned int Limit, unsigned int DispatchLimit )
{
    int Result;

    Result = Services->TickAlgorithms( Limit / 2 );
    if ( Result >= 0 ) {
        TickServices( Limit / 2, DispatchLimit );
    }
    return Result;
}

// UbiClients::CallAlgorithm
int UbiClients::CallAlgorithm( unsigned int Function, const AlgorithmValue* Values, int Count,
    AlgorithmCallback Callback, void* UserData, unsigned int* CallId )
{
    if ( !bRouterConnected || Router == 0 ) {
        return ErrorNoServices;
    }
    bServicesConnected = Services->Open( Router, &ServiceMessages, Handler, Name,
        Version );
    return Services->CallAlgorithm( Function, Values, Count, Callback, UserData, CallId );
}

// UbiClients::GetLocalAddressText: the address of this machine; looked up when it is not known yet.
bool UbiClients::GetLocalAddressText( char* Text )
{
    if ( strcmp( LocalAddress, "" ) == 0 ) {
        if ( !GetLocalAddress( LocalAddress, LocalNetmask, 2, 0 ) ) {
            return false;
        }
    }
    strncpy( Text, LocalAddress, sizeof( LocalAddress ) );
    return true;
}

// UbiClients::TickPersistentData
bool UbiClients::TickPersistentData( unsigned int Limit, unsigned int DispatchLimit )
{
    Services->TickPersistentData( Limit );
    return TickServices( Limit, DispatchLimit );
}

// UbiClients::OpenPersistentData: asks for the service that keeps data for the players.
bool UbiClients::OpenPersistentData()
{
    if ( !bRouterConnected || Router == 0 ) {
        return false;
    }
    bServicesConnected = Services->Open( Router, &ServiceMessages, Handler, Name,
        Version );
    return Services->AskPersistentService();
}

// UbiClients::ClosePersistentData
bool UbiClients::ClosePersistentData()
{
    Services->DisconnectPersistent();
    if ( !Services->IsProxyReady() ) {
        Services->Close();
    }
    return true;
}

// UbiClients::ReadPrivateData
int UbiClients::ReadPrivateData( const char* Group, int First, int Second )
{
    return Services->ReadPrivateData( Name, Group, First, Second );
}

// UbiClients::StorePrivateData
int UbiClients::StorePrivateData( const char* Group, int First, int Second, const char* Data,
    int Size )
{
    return Services->StorePrivateData( Name, Group, First, Second, Data, Size );
}

// UbiClients::ReadPublicData: of the player named, or of this one.
int UbiClients::ReadPublicData( const char* Group, int First, int Second, const char* PlayerName )
{
    if ( PlayerName == 0 ) {
        return Services->ReadPublicData( Name, Group, First, Second );
    }
    return Services->ReadPublicData( PlayerName, Group, First, Second );
}

// UbiClients::StorePublicData
int UbiClients::StorePublicData( const char* Group, int First, int Second, const char* Data,
    int Size )
{
    return Services->StorePublicData( Name, Group, First, Second, Data, Size );
}

// GetUbiLocalAddress: the address of this machine as the clients know it.
bool __stdcall GetUbiLocalAddress( char* Text )
{
    return Clients->GetLocalAddressText( Text );
}
