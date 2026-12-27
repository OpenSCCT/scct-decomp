// gl_client.h -- clGLClient, the front object of the ubi.com library
//
// clGLClient and the classes of callbacks are named by the type information of the image.
// The names of the members are invented after the messages they send.

#ifndef CAMPAIGN_UBI_GL_CLIENT_H
#define CAMPAIGN_UBI_GL_CLIENT_H

#include "clients.h"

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
    int SendAddIgnoreFriend( const char* Name );
    int SendDelIgnoreFriend( const char* Name );
    int SendIgnoreList();
    bool OpenLobby( const char* Name, signed char Flag, unsigned short LocalPort );
    bool SendCreateRoom( int GroupId, int ServerId, const char* Name, const char* Game,
        unsigned short Kind, unsigned short MaxPlayers, unsigned short MaxVisitors,
        const char* Info, int InfoSize, const char* SecondBlock, int SecondBlockSize,
        const char* Password, const char* Version, const char* GameVersion );
    bool SendUpdateGroupSettings( int RoomId, int ServerId, signed char unk_a2, signed char unk_a3,
        signed char unk_a4, int MaxPlayers, int MaxVisitors, const char* Password, const void* Info,
        int InfoSize, const void* SecondBlock, int SecondBlockSize );
    bool SendLogin( const char* Name, const char* Password, const char* Version, bool bFlag );
    bool SendJoinRoom( int RoomId, int ServerId, const char* Password, bool bFlag,
        const char* GameVersion, int Flags );
    bool SendGameReady( int RoomId, int ServerId, const void* Block, int BlockSize,
        unsigned short Kind, const char* Text );
    bool SetLadderGroup( const char* Name, bool bFlag );
    bool AskPlayers( const char** Names, unsigned Count );
    bool AskPlayersInfo( const char** Names, unsigned Count );

    // Requests that go to the clients as they are.
    bool TickAccounts( unsigned int Limit, unsigned int DispatchLimit );
    bool CloseRouter();
    bool SendLoginWaitModule( const char* Name );
    bool SendJoinWaitModule();
    bool SendPlayerInfo( const char* Name );
    bool SendModifyUser( const char* Password, const char* First, const char* Second,
        const char* Third, const char* Fourth );
    bool SendNewUserRequest( const char* Version, const char* Name, const char* Password,
        const char* First, const char* Second, const char* Third, const char* Fourth );
    bool SendMessageOfTheDay( const char* Language );
    bool TickQueries( unsigned int Limit, unsigned int DispatchLimit );
    bool SendDisconnectFriends();
    bool SendLoginFriends( int First, int Second );
    bool SendAddFriend( const char* Name, const char* Text, int Number );
    bool SendDelFriend( const char* Name );
    bool SendPeerPlayer( const char* Name, const void* Info, int InfoSize );
    bool TickLobby( unsigned int Limit, unsigned int DispatchLimit );
    bool CloseLobby();
    bool ConfirmLobbyServer( int ServerId );
    bool SendJoinLobby( int GroupId, int ServerId, const char* Password, int Flags );
    bool SendLeaveGroup( int GroupId, int ServerId );
    bool SendGetGroupInfo( int GroupId, int ServerId, int Number );
    bool SendStartMatch( int RoomId, int ServerId, unsigned int Number );
    bool SendFinishMatch( int RoomId, int ServerId );
    bool OpenResults( int Id );
    bool SetResult( const char* Name, int Key, int Value );
    bool SendResults( int RoomId, int ServerId );
    bool CloseResults();
    bool SendPlayerMatchStarted( int RoomId, int ServerId );
    bool SendPlayerMatchFinished( int RoomId, int ServerId );
    bool SendKickPlayer( int RoomId, int ServerId, const char* Name, const char* Reason );
    bool SendGameFinished( int RoomId, int ServerId );
    bool SendGameConnected( int RoomId, int ServerId );
    bool SendStartGame( int RoomId, int ServerId );
    bool SendBanPlayer( int RoomId, int ServerId, const char* Name, const char* Reason );
    bool SendUnbanPlayer( int RoomId, int ServerId, const char* Name );
    bool SendChangePlayerInfo( const void* Info, int InfoSize );
    bool SendGetPlayerGroup( const char* Name );
    bool SendLobbyRequest6d( const char* Game );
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
    int CallAlgorithm( unsigned int Function, const AlgorithmValue* Values, int Count, AlgorithmCallback
        Callback, void* UserData, unsigned int* CallId );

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

    UbiClients* Clients;
};

// Whether a clGLClient exists.
extern bool bClientExists;

#endif
