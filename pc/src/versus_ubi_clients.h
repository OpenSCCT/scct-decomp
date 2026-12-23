// versus_ubi_clients.h -- the clients behind clGLClient, the ubi.com library's front object
//
// None of these classes has type information: their names and the names of their members are
// invented. A function named after a number handles or sends the message with that number.

#ifndef VERSUS_UBI_CLIENTS_H
#define VERSUS_UBI_CLIENTS_H

#include "versus_ubi_lobby_client.h"

// GetElapsedTime: the milliseconds since the last call.
unsigned int GetElapsedTime();

bool __stdcall UnkFunc_10b6eae0( char* unk_a0, char* unk_a1, int unk_a2, int unk_a3 );

// AccountClient: logging on, and the player's account.
class AccountClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    AccountClient()
    {
        Message = 0;
        Connection = 0;
        Messages = 0;
        Callbacks = new clLoginCB;
        bUserCallbacks = false;
    }

    ~AccountClient();
    bool SetConnection( CConnection* InConnection, CMsgQueue* InMessages );
    bool ClearConnection();
    bool Open( const char* Address, unsigned short Port );
    bool OnRouterLost();
    bool SendRequest4d( const char* Text );
    bool OnMessage01();
    bool OnMessage13();
    bool OnMessage4d();
    bool OnMessage5d();
    bool OnMessage62();
    bool OnMessage66();
    bool OnMessageb5();
    bool OnMessagede();

private:
    CCurMessage* Message;
    CConnection* Connection;
    CMsgQueue* Messages;
    clLoginCB* Callbacks;
    bool bUserCallbacks;
};

// QueryClient: questions about other players.
class QueryClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    QueryClient()
    {
        Message = 0;
        Connection = 0;
        Callbacks = new clFriendsCB;
        bUserCallbacks = false;
    }

    ~QueryClient();
    bool SetConnection( CConnection* InConnection, CMsgQueue* InMessages );
    bool ClearConnection();
    bool SendRequest08( const char* Name, int Flag );
    int SendRequest54();
    bool OnMessage08();
    bool OnMessage4a();
    bool OnMessage4b();
    bool OnMessage4c();
    bool OnMessage4e();
    bool OnMessage4f();
    bool OnMessage50();
    bool OnMessage51();
    bool OnMessage54();
    bool OnMessage55();
    bool OnMessage58();
    bool OnMessage5a();
    bool OnMessage5b();
    bool OnMessage65();
    bool OnMessage85();
    bool OnMessage98();

private:
    CCurMessage* Message;
    CConnection* Connection;
    CMsgQueue* Messages;
    clFriendsCB* Callbacks;
    bool bUserCallbacks;
};

// CProxyHandler: hears of the services behind the router, and passes what it hears on as a
// message for ServiceClient.
class CProxyHandler : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~CProxyHandler()
    {
    }

    virtual void OnReply66( unsigned short RequestType, unsigned short Result,
        clDataList* Values );
    virtual void OnReply5d( unsigned short RequestType, unsigned short Result,
        clDataList* Values );
    virtual void OnReply4d( unsigned short RequestType, unsigned short Result,
        clDataList* Values );
    virtual void OnMessage( int unk_a0, unsigned short MessageType, int RequestId,
        clDataList* Data );
};

// ServiceProxy: the services behind the router, each found under its name.
class ServiceProxy {
public:
    bool IsReady();
};

// ServiceClient: the ladders, the persistent data and the remote algorithms.
class ServiceClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    ServiceClient();
    ~ServiceClient();
    bool Open( CConnection* InRouter, CMsgQueue* InMessages, CProxyHandler* InHandler,
        const char* Name, const char* Password );
    void Close();
    CCurMessage* GetMessage();
    bool OnRouterLost();
    bool OnMessage01( unsigned char* Result, int* Error );
    bool OnMessage02( unsigned char* Result, int* Error );
    bool OnMessage4d();
    bool OnMessage5d();
    bool OnMessage66();
    bool OnMessagec8();
    bool OnMessagec9();
    bool OnMessage( unsigned short MessageType );

    bool CloseLadders();
    void TickLadders( unsigned int Limit );
    bool AskLadder( int unk_a0, int unk_a1, int unk_a2 );
    bool SetLadderFields( const char** Names, int Count, bool bFlag );
    bool AskLadderGroup( const char* Name, bool bFlag );
    int CloseAlgorithms();
    int TickAlgorithms( unsigned int Limit );
    int CallAlgorithm( int unk_a0, int unk_a1, int unk_a2, int unk_a3, int unk_a4, int unk_a5 );

    // Whether the services can be called.
    bool IsProxyReady()
    {
        return Proxy != 0 && Proxy->IsReady();
    }

    CConnection* Router;
    ServiceProxy* Proxy;
    unsigned char unk_0c[0xb8 - 0xc];
};

// clPlayerResults: the results of one player, each under its number.
class clPlayerResults : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clPlayerResults()
    {
    }

    virtual ~clPlayerResults()
    {
    }

    ExtAlloc::map<int, int, _STL::less<int> > Values;
    char Name[0x10];
    int unk_28;
    int unk_2c;
    int unk_30;
};

// clMatchResults: the results of a match, player by player.
class clMatchResults : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clMatchResults( int InId )
        : Id( InId )
        , unk_1c( 0 )
    {
    }

    virtual ~clMatchResults()
    {
    }

    // Set: keeps one value of a player.
    void Set( const char* Name, int Key, int Value );
    void Write( clDataList* Data );

    void Clear()
    {
        Players.clear();
    }

    ExtAlloc::map<_STL::string, clPlayerResults, _STL::less<_STL::string> > Players;
    int Id;
    int unk_1c;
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
    bool SendAccountRequest4d( const char* InName );
    bool SendAccountRequest66( const char* InName, const char* InPassword, const char* InVersion,
        bool bFlag );
    bool TickQueries( unsigned int Limit, unsigned int DispatchLimit );
    bool OpenQueries( const char* InName, int Flag );
    int SendQueryRequest54();
    bool TickLobby( unsigned int Limit, unsigned int DispatchLimit );
    bool OpenLobby( const char* InName, signed char Flag, unsigned short LocalPort );
    bool SendLobbyRequest18( int RoomId, int ServerId, const char* InText, bool bFlag,
        const char* Second, int Number );
    bool SendLobbyRequest0c( int RoomId, int ServerId, const char* InName,
        const char* InPassword, unsigned short Kind, unsigned short First,
        unsigned short Second, const char* Block, int BlockSize, const char* SecondBlock,
        int SecondBlockSize, const char* Third, const char* Fourth, const char* Fifth );
    bool SendLobbyRequest1f( int RoomId, int ServerId, signed char unk_a2, signed char unk_a3,
        signed char unk_a4, int unk_a5, int unk_a6, const char* InText, const void* Block,
        int BlockSize, const void* SecondBlock, int SecondBlockSize );
    bool SetLoginCallbacks( clLoginCallbacks* Callbacks );
    bool SetFriendsCallbacks( clFriendsCallbacks* Callbacks );
    bool SetLobbyCallbacks( clLobbyCallbacks* Callbacks );
    bool SetPersistentCallbacks( clPersistentCallbacks* Callbacks );
    bool SetLadderCallbacks( clLadderQueryCallbacks* Callbacks );
    int SendQueryRequest4f( const char* InName );
    int SendQueryRequest50( const char* InName );
    bool AskPlayers( const char** Names, unsigned Count, bool bInfo );
    bool SetResult( const char* InName, int Key, int Value );
    bool SendResults( int RoomId, int ServerId );
    bool CloseResults();
    bool SendLobbyRequest21( int RoomId, int ServerId, const void* Block, int BlockSize,
        unsigned short Kind, const char* InText );
    bool TickServices( unsigned int Limit, unsigned int DispatchLimit );
    bool CloseLadders();
    void TickLadders( unsigned int Limit, unsigned int DispatchLimit );
    bool AskLadder( int unk_a0, int unk_a1, int unk_a2 );
    bool SetLadderFields( const char** Names, int Count, bool bFlag );
    bool AskLadderGroup( const char* InName, bool bFlag );
    int CloseAlgorithms();
    int TickAlgorithms( unsigned int Limit, unsigned int DispatchLimit );
    int CallAlgorithm( int unk_a0, int unk_a1, int unk_a2, int unk_a3, int unk_a4, int unk_a5 );

    char Name[0x21];
    char ServicePassword[0x21];
    char Password[0x81];
    char Version[0x81];
    bool bRouterConnected;
    bool bServicesConnected;
    bool bLobbyConnected;
    unsigned char unk_14b;
    CConnection* Router;
    AccountClient* Accounts;
    QueryClient* Queries;
    LobbyClient* Lobby;
    ServiceClient* Services;
    clMatchResults* MatchResults;
    CMsgQueue* AccountMessages;
    CMsgQueue QueryMessages;
    CMsgQueue LobbyMessages;
    CMsgQueue ServiceMessages;
    int unk_1a4;
    CProxyHandler* Handler;
};

// The clients of the program: the last ones made.
extern UbiClients* Clients;

#endif
