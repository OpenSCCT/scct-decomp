// versus_ubi_clients.cpp -- the clients behind clGLClient: receiving and handing out messages
//
// The names are invented, see versus_ubi_clients.h.

#include "versus_ubi_clients.h"

// UbiClients::UbiClients
UbiClients::UbiClients()
{
    Router = 0;
    bRouterConnected = false;
    bServicesConnected = false;
    memset( Name, 0, 0x10 );
    memset( Password, 0, sizeof( Password ) );
    memset( Version, 0, sizeof( Version ) );
    AccountMessages = new CMsgQueue;
    Accounts = new AccountClient;
    Queries = new QueryClient;
    Lobby = new LobbyClient;
    MatchResults = 0;
    UnkFunc_10b6eae0( Password, Version, 0, 0 );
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
    if ( Queries != 0 ) {
        delete Queries;
        Queries = 0;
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
void CProxyHandler::OnMessage( unsigned short, unsigned short MessageType, int RequestId,
    clDataList* Data )
{
    unsigned char Result = 0;
    clDataList Reply;
    clDataList Request;
    clDataList Values;

    Data->GetNumber( &Result, 0 );
    if ( Result != 0x26 && Result != 0x27 ) {
        return;
    }
    Data->GetList( &Values, 1 );
    Request.Add( (int)MessageType );
    Request.Add( Values );
    Request.Add( RequestId );
    Reply.Add( (int)Result );
    Reply.Add( Request );
    Clients->AddServiceMessage( new CCurMessage( 0xcc, &Reply, 0 ) );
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
    if ( Type >= 0x26 && Type <= 0x27 ) {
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
        Queries->ClearConnection();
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

    if ( Message->Type >= 0x26 && Message->Type <= 0x27 ) {
        Message->Data->GetBytes( &Kind, 1, 0 );
        Type = Kind;
    } else {
        Type = Message->Type;
    }
    switch ( Type ) {
    case 0x01:
    case 0x13:
    case 0x4d:
    case 0x5d:
    case 0x62:
    case 0x66:
    case 0xb5:
    case 0xde:
        AccountMessages->Add( Message );
        break;
    case 0x08:
    case 0x4a:
    case 0x4b:
    case 0x4c:
    case 0x4e:
    case 0x4f:
    case 0x50:
    case 0x51:
    case 0x54:
    case 0x55:
    case 0x58:
    case 0x5a:
    case 0x5b:
    case 0x65:
    case 0x85:
    case 0x98:
        QueryMessages.Add( Message );
        break;
    case 0xd1:
        switch ( (unsigned short)GetMessageType( Message ) ) {
        default:
            if ( bLobbyConnected ) {
                LobbyMessages.Add( Message );
            }
            break;
        case 0x13:
            if ( bLobbyConnected ) {
                LobbyMessages.Add( Message );
                Lobby->ReadConfirmation();
            }
            break;
        case 3:
            if ( bLobbyConnected ) {
                LobbyMessages.Add( Message );
                Lobby->OnMessage03( &Kind, &Error );
            }
            break;
        }
        break;
    case 0xcc:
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
    if ( GetMessageType( Message ) != 0xd2 ) {
        LobbyMessages.Add( Message );
    } else {
        LobbyMessages.Add( Message );
        Lobby->OnMessaged2();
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
        case 0x13:
            Accounts->OnMessage13();
            break;
        case 0x5d:
            Accounts->OnMessage5d();
            break;
        case 0x66:
            Accounts->OnMessage66();
            break;
        case 0x4d:
            Accounts->OnMessage4d();
            break;
        case 0xb5:
            Accounts->OnMessageb5();
            break;
        case 0x01:
            Accounts->OnMessage01();
            break;
        case 0x62:
            Accounts->OnMessage62();
        case 0xde:
            Accounts->OnMessagede();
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

// UbiClients::SendAccountRequest4d
bool UbiClients::SendAccountRequest4d( const char* InName )
{
    strncpy( Name, InName, 0x10 );
    return Accounts->SendRequest4d( InName );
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
    while ( ( Type = QueryMessages.GetFirstType() ) != 0 ) {
        switch ( Type ) {
        case 0x4e:
            Queries->OnMessage4e();
            break;
        case 0x4b:
            Queries->OnMessage4b();
            break;
        case 0x4c:
            Queries->OnMessage4c();
            break;
        case 0x4f:
            Queries->OnMessage4f();
            break;
        case 0x50:
            Queries->OnMessage50();
            break;
        case 0x54:
            Queries->OnMessage54();
            break;
        case 0x55:
            Queries->OnMessage55();
            break;
        case 0x65:
            Queries->OnMessage65();
            break;
        case 0x58:
            Queries->OnMessage58();
            break;
        case 0x5a:
            Queries->OnMessage5a();
            break;
        case 0x5b:
            Queries->OnMessage5b();
            break;
        case 0x85:
            Queries->OnMessage85();
            break;
        case 0x51:
            Queries->OnMessage51();
            break;
        case 0x4a:
            Queries->OnMessage4a();
            break;
        case 0x08:
            Queries->OnMessage08();
            break;
        case 0x98:
            Queries->OnMessage98();
            break;
        default:
            delete QueryMessages.Take( Type );
            break;
        }
        Elapsed += GetElapsedTime();
        if ( Elapsed > DispatchLimit ) {
            break;
        }
    }
    return true;
}

// UbiClients::OpenQueries
bool UbiClients::OpenQueries( const char* InName, int Flag )
{
    if ( !bRouterConnected || Router == 0 ) {
        return false;
    }
    QueryMessages.Clear();
    Queries->SetConnection( Router, &QueryMessages );
    return Queries->SendRequest08( InName, Flag );
}

// UbiClients::SendQueryRequest54
int UbiClients::SendQueryRequest54()
{
    if ( !bRouterConnected ) {
        return ErrorNotConnected;
    }
    return Queries->SendRequest54();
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
        case 0x15:
            Lobby->OnMessage15();
            break;
        case 0x12:
            Lobby->OnMessage12();
            break;
        case 0x2b:
            Lobby->OnMessage2b();
            if ( !Lobby->bConnected ) {
                bLobbyConnected = false;
                Lobby->CloseConnection();
                return false;
            }
            break;
        case 0x17:
            Lobby->OnMessage17();
            break;
        case 0x18:
            Lobby->OnMessage18();
            break;
        case 0x0c:
            Lobby->OnMessage0c();
            break;
        case 0x36:
            Lobby->OnMessage36();
            break;
        case 0x37:
            Lobby->OnMessage37();
            break;
        case 0x35:
            Lobby->OnMessage35();
            break;
        case 0x09:
            Lobby->OnMessage09();
            break;
        case 0x32:
            Lobby->OnMessage32();
            break;
        case 0x33:
            Lobby->OnMessage33();
            break;
        case 0x11:
            Lobby->OnMessage11();
            break;
        case 0x1b:
            Lobby->OnMessage1b();
            break;
        case 0x3b:
            Lobby->OnMessage3b();
            break;
        case 0x2d:
            Lobby->OnMessage2d();
            break;
        case 0x0a:
            Lobby->OnMessage0a();
            break;
        case 0x3d:
            Lobby->OnMessage3d();
            break;
        case 0x0e:
            Lobby->OnMessage0e();
            break;
        case 0x2e:
            Lobby->OnMessage2e();
            break;
        case 0x08:
            Lobby->OnMessage08();
            break;
        case 0x39:
            Lobby->OnMessage39();
            break;
        case 0x3e:
            Lobby->OnMessage3e();
            break;
        case 0x1e:
            Lobby->OnMessage1e();
            break;
        case 0x1f:
            Lobby->OnMessage1f();
            break;
        case 0x20:
            Lobby->OnMessage20();
            break;
        case 0x21:
            Lobby->OnMessage21();
            break;
        case 0x38:
            Lobby->OnMessage38();
            break;
        case 0x0f:
            Lobby->OnMessage0f();
            break;
        case 0x97:
            Lobby->OnMessage97();
            break;
        case 0x29:
            Lobby->OnMessage29();
            break;
        case 0x24:
            Lobby->OnMessage24();
            break;
        case 0x28:
            Lobby->OnMessage28();
            break;
        case 0x40:
            Lobby->OnMessage40();
            break;
        case 0x3f:
            Lobby->OnMessage3f();
            break;
        case 0x41:
            Lobby->OnMessage41();
            break;
        case 0x06:
            Lobby->OnMessage06();
            break;
        case 0x2a:
            Lobby->OnMessage2a();
            break;
        case 0x42:
            Lobby->OnMessage42();
            break;
        case 0x6a:
            Lobby->OnMessage6a();
            break;
        case 0x45:
            Lobby->OnMessage45();
            break;
        case 0x47:
            Lobby->OnMessage47();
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
    Lobby->OpenConnection( Router, &LobbyMessages, Name, Password, Version );
    bLobbyConnected = Lobby->SendLogon( InName, Flag, LocalPort );
    unk_1a4 = 0;
    return bLobbyConnected;
}

// UbiClients::SendLobbyRequest18
bool UbiClients::SendLobbyRequest18( int RoomId, int ServerId, const char* InText, bool bFlag,
    const char* Second, int Number )
{
    return Lobby->SendRequest18( RoomId, ServerId, InText, bFlag, Second, Number );
}

// UbiClients::SendLobbyRequest0c
bool UbiClients::SendLobbyRequest0c( int RoomId, int ServerId, const char* InName,
    const char* InPassword, unsigned short Kind, unsigned short First, unsigned short Second,
    const char* Block, int BlockSize, const char* SecondBlock, int SecondBlockSize,
    const char* Third, const char* Fourth, const char* Fifth )
{
    return Lobby->SendRequest0c( RoomId, ServerId, InName, InPassword, Kind, First, Second, Block,
        BlockSize, SecondBlock, SecondBlockSize, Third, Fourth, Fifth );
}

// UbiClients::SendLobbyRequest1f
bool UbiClients::SendLobbyRequest1f( int RoomId, int ServerId, signed char unk_a2,
    signed char unk_a3, signed char unk_a4, int unk_a5, int unk_a6, const char* InText,
    const void* Block, int BlockSize, const void* SecondBlock, int SecondBlockSize )
{
    return Lobby->SendRequest1f( RoomId, ServerId, unk_a2, unk_a3, unk_a4, unk_a5, unk_a6, InText,
        Block, BlockSize, SecondBlock, SecondBlockSize );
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

    bool bSent = Lobby->SendRequest1e( RoomId, ServerId, Data );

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

// UbiClients::SendLobbyRequest21: with a text of its own, or with the password of the player.
bool UbiClients::SendLobbyRequest21( int RoomId, int ServerId, const void* Block, int BlockSize,
    unsigned short Kind, const char* InText )
{
    if ( InText == 0 ) {
        return Lobby->SendRequest21( RoomId, ServerId, Block, BlockSize, Password, Kind );
    }
    return Lobby->SendRequest21( RoomId, ServerId, Block, BlockSize, InText, Kind );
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
        case 0x66:
            Services->OnMessage66();
            break;
        case 0x5d:
            Services->OnMessage5d();
            break;
        case 0x4d:
            Services->OnMessage4d();
            break;
        case 0xc9:
            Services->OnMessagec9();
            if ( !Services->IsProxyReady() ) {
                Services->Close();
                bServicesConnected = false;
                return false;
            }
            break;
        case 0xc8:
            Services->OnMessagec8();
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
        ServicePassword );
    return Services->AskLadder( InName, In2c, In30 );
}

// UbiClients::AskLadderPlayers
bool UbiClients::AskLadderPlayers( const char** Names, unsigned Count, bool bExact )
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
int UbiClients::CallAlgorithm( int Function, const AlgorithmValue* Values, int Count,
    AlgorithmCallback Callback, void* UserData, unsigned int* CallId )
{
    if ( !bRouterConnected || Router == 0 ) {
        return ErrorNoServices;
    }
    bServicesConnected = Services->Open( Router, &ServiceMessages, Handler, Name,
        ServicePassword );
    return Services->CallAlgorithm( Function, Values, Count, Callback, UserData, CallId );
}
