// versus_ubi_clients.h -- the clients behind clGLClient, the ubi.com library's front object
//
// None of these classes has type information: their names and the names of their members are
// invented. A function named after a number handles or sends the message with that number.

#ifndef VERSUS_UBI_CLIENTS_H
#define VERSUS_UBI_CLIENTS_H

#include "versus_ubi_account_client.h"
#include "versus_ubi_lobby_client.h"
#include "versus_ubi_query_client.h"
#include "versus_ubi_match_players.h"
#include "versus_ubi_services.h"

// GetElapsedTime: the milliseconds since the last call.
unsigned int GetElapsedTime();

bool __stdcall UnkFunc_10b6eae0( char* unk_a0, char* unk_a1, int unk_a2, int unk_a3 );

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
    virtual void OnMessage( unsigned short ProxyId, unsigned short MessageType, int RequestId,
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
    bool OpenResults( int Id );
    bool SetResult( const char* InName, int Key, int Value );
    bool SendResults( int RoomId, int ServerId );
    bool CloseResults();
    bool SendLobbyRequest21( int RoomId, int ServerId, const void* Block, int BlockSize,
        unsigned short Kind, const char* InText );
    bool TickServices( unsigned int Limit, unsigned int DispatchLimit );
    bool CloseLadders();
    void TickLadders( unsigned int Limit, unsigned int DispatchLimit );
    bool AskLadder( const char* InName, int In2c, int In30 );
    bool AskLadderPlayers( const char** Names, unsigned Count, bool bExact );
    bool SetLadderGroup( const char* InName, bool bFlag );
    int CloseAlgorithms();
    int TickAlgorithms( unsigned int Limit, unsigned int DispatchLimit );
    int CallAlgorithm( int Function, const AlgorithmValue* Values, int Count,
        AlgorithmCallback Callback, void* UserData, unsigned int* CallId );

    // Requests that go to one of the clients as they are.
    bool CloseRouter();
    bool SendAccountRequest5d();
    bool SendAccountRequest13( const char* Text );
    bool SendAccountRequest62( const char* First, const char* Second, const char* Third, const
        char* Fourth, const char* Fifth );
    bool SendAccountRequest01( const char* First, const char* Second, const char* Third, const
        char* Fourth, const char* Fifth, const char* Sixth, const char* Seventh );
    bool SendAccountRequestde( const char* Text );
    bool SendQueryRequest5c();
    bool SendQueryRequest4b( const char* First, const char* Second, int Number );
    bool SendQueryRequest4c( const char* Text );
    bool SendQueryRequest5b( const char* Text, const void* Block, int BlockSize );
    bool ConfirmLobbyServer( int ServerId );
    bool CloseLobby();
    bool SendLobbyRequest17( int RoomId, int ServerId, const char* Text, int Number );
    bool SendLobbyRequest08( int RoomId, int ServerId );
    bool SendLobbyRequest11( int RoomId, int ServerId, int Number );
    bool SendLobbyRequest2d( int RoomId, int ServerId );
    bool SendLobbyRequest2c( int RoomId, int ServerId );
    bool SendLobbyRequest46( int RoomId, int ServerId );
    bool SendLobbyRequest0a( int RoomId, int ServerId, const char* First, const char* Second );
    bool SendLobbyRequest23( int RoomId, int ServerId );
    bool SendLobbyRequest22( int RoomId, int ServerId );
    bool SendLobbyRequest0f( int RoomId, int ServerId );
    bool SendLobbyRequest09( int RoomId, int ServerId, int Number );
    bool SendLobbyRequest24( int RoomId, int ServerId, const char* First, const char* Second );
    bool SendLobbyRequest28( int RoomId, int ServerId, const char* Text );
    bool SendLobbyRequest2a( const void* Block, int BlockSize );
    bool SendLobbyRequest6a( const char* Text );
    bool SendLobbyRequest6d( const char* Text );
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
