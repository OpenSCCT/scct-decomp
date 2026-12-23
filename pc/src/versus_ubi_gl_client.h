// versus_ubi_gl_client.h -- clGLClient, the front object of the ubi.com library
//
// clGLClient and the classes of callbacks are named by the type information of the image.
// The names of the members are invented, except those that are placeholders: what a callback is
// told is not established here, so it is named after its slot.

#ifndef VERSUS_UBI_GL_CLIENT_H
#define VERSUS_UBI_GL_CLIENT_H

#include "versus_ubi_clients.h"

// clGLClient: the front object. Everything it is asked goes to the clients behind it.
class clGLClient : public clLoginCallbacks,
                   public clFriendsCallbacks,
                   public clLobbyCallbacks,
                   public clPersistentCallbacks,
                   public clLadderQueryCallbacks {
public:
    enum { ErrorNotOpen = 0x82255001 };

    clGLClient();
    virtual ~clGLClient();

    bool OpenRouter( const char* Address, unsigned short Port );
    int SendQueryRequest4f( const char* Name );
    int SendQueryRequest50( const char* Name );
    int SendQueryRequest54();
    bool OpenLobby( const char* Name, signed char Flag, unsigned short LocalPort );
    bool SendLobbyRequest0c( int RoomId, int ServerId, const char* Name, const char* Password,
        unsigned short Kind, unsigned short First, unsigned short Second, const char* Block,
        int BlockSize, const char* SecondBlock, int SecondBlockSize, const char* Third,
        const char* Fourth, const char* Fifth );
    bool SendLobbyRequest1f( int RoomId, int ServerId, signed char unk_a2, signed char unk_a3,
        signed char unk_a4, int unk_a5, int unk_a6, const char* Text, const void* Block,
        int BlockSize, const void* SecondBlock, int SecondBlockSize );
    bool SendAccountRequest66( const char* Name, const char* Password, const char* Version,
        bool bFlag );
    bool SendLobbyRequest18( int RoomId, int ServerId, const char* Text, bool bFlag,
        const char* Second, int Number );
    bool SendLobbyRequest21( int RoomId, int ServerId, const void* Block, int BlockSize,
        unsigned short Kind, const char* Text );
    bool SetLadderGroup( const char* Name, bool bFlag );
    bool AskPlayers( const char** Names, unsigned Count );
    bool AskPlayersInfo( const char** Names, unsigned Count );

    // Requests that go to the clients as they are.
    bool TickAccounts( unsigned int Limit, unsigned int DispatchLimit );
    bool CloseRouter();
    bool SendAccountRequest4d( const char* Name );
    bool SendAccountRequest5d();
    bool SendAccountRequest13( const char* Text );
    bool SendAccountRequest62( const char* First, const char* Second, const char* Third, const
        char* Fourth, const char* Fifth );
    bool SendAccountRequest01( const char* First, const char* Second, const char* Third, const
        char* Fourth, const char* Fifth, const char* Sixth, const char* Seventh );
    bool SendAccountRequestde( const char* Text );
    bool TickQueries( unsigned int Limit, unsigned int DispatchLimit );
    bool SendQueryRequest5c();
    bool OpenQueries( const char* Name, int Flag );
    bool SendQueryRequest4b( const char* First, const char* Second, int Number );
    bool SendQueryRequest4c( const char* Text );
    bool SendQueryRequest5b( const char* Text, const void* Block, int BlockSize );
    bool TickLobby( unsigned int Limit, unsigned int DispatchLimit );
    bool CloseLobby();
    bool ConfirmLobbyServer( int ServerId );
    bool SendLobbyRequest17( int RoomId, int ServerId, const char* Text, int Number );
    bool SendLobbyRequest08( int RoomId, int ServerId );
    bool SendLobbyRequest09( int RoomId, int ServerId, int Number );
    bool SendLobbyRequest11( int RoomId, int ServerId, int Number );
    bool SendLobbyRequest2d( int RoomId, int ServerId );
    bool OpenResults( int Id );
    bool SetResult( const char* Name, int Key, int Value );
    bool SendResults( int RoomId, int ServerId );
    bool CloseResults();
    bool SendLobbyRequest2c( int RoomId, int ServerId );
    bool SendLobbyRequest46( int RoomId, int ServerId );
    bool SendLobbyRequest0a( int RoomId, int ServerId, const char* First, const char* Second );
    bool SendLobbyRequest23( int RoomId, int ServerId );
    bool SendLobbyRequest22( int RoomId, int ServerId );
    bool SendLobbyRequest0f( int RoomId, int ServerId );
    bool SendLobbyRequest24( int RoomId, int ServerId, const char* First, const char* Second );
    bool SendLobbyRequest28( int RoomId, int ServerId, const char* Text );
    bool SendLobbyRequest2a( const void* Block, int BlockSize );
    bool SendLobbyRequest6a( const char* Text );
    bool SendLobbyRequest6d( const char* Text );
    bool OpenLadders( const char* Language );
    bool CloseLadders();
    void TickLadders( unsigned int Limit, unsigned int DispatchLimit );
    int SendLadderRequest();
    bool AskLadder( const char* Name, int In2c, int In30 );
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
    int CloseAlgorithms();
    int TickAlgorithms( unsigned int Limit, unsigned int DispatchLimit );
    int CallAlgorithm( int Function, const AlgorithmValue* Values, int Count, AlgorithmCallback
        Callback, void* UserData, unsigned int* CallId );

    UbiClients* Clients;
};

// Whether a clGLClient exists.
extern bool bClientExists;

#endif
