// online_client.h -- the game's client of the ubi.com service: accounts, friends, rooms, chat and
// CD keys
//
// The object is 0x2754 bytes (the allocation at 0x1a4b20). Its base class is named by the type
// information of the library; every other name here is invented after what the member is used for.
// Offsets come from the constructor at 0x208aa0 and from the functions around it.
#ifndef CAMPAIGN_NETZ_ONLINE_CLIENT_H
#define CAMPAIGN_NETZ_ONLINE_CLIENT_H

#include "../core/memory_allocator.h"
#include <list>
#include <string>
#include "../core/app_text.h"
#include "../core/app_memory.h"
#include "../core/app_strings.h"
#include "../core/platform_windows.h"
#include <string.h>
#include "../core/containers.h"
#include "../lib/win32/kernel32.h"
#include "../menus/option_values.h"
#include "online_ubi_views.h"
#include "online_pinger.h"

// The lock of the service's state: its threads and the game share it.
extern _RTL_CRITICAL_SECTION GOnlineLock;                       // 0x112238a4

// How often a step of the service was tried again.
extern INT GAddressRetries;                                     // 0x112238c0
extern DWORD GAddressTicks;                                     // 0x112238c4
extern DWORD GPingTicks;                                        // 0x112238c8

// The version of the game as a text.
extern const TCHAR *GOnlineVersionText;                         // 0x112238bc

// The name and the two versions under which the service knows the game.
extern const char *GOnlineGameVersion;                          // 0x110dc784
extern const char *GOnlineGameName;                             // 0x110dc798
extern const char *GOnlineClientVersion;                        // 0x110dc79c

enum {
    UBI_PORT_HOST = 0x238f,                 // where the host listens
    UBI_PORT_HOST_SECOND = 0x238e,
    UBI_PORT_ADDRESS = 0x2392,
    UBI_PORT_CD_KEY = 0x2393,
    UBI_PORT_SERVER_BROWSER = 0x22b8
};

// FOnlineRoom::Flags
enum { ROOMFLAG_Started = 8 };              // guess

// What the service reports as success.
enum { UBI_ANSWER_OK = 0x26 };

// COnlineClient::LoginState
enum {
    ONLINE_Busy = 0,                        // the thread works on a step
    ONLINE_LoggedOut = 1,
    ONLINE_ToRouter = 2,                    // the client looks for the service
    ONLINE_ToServer = 7,                    // the router named a server
    ONLINE_LoggedIn = 9
};

// COnlineClient::ChatState
enum {
    CHAT_Failed = 0,
    CHAT_Off = 1,
    CHAT_Wanted = 2,
    CHAT_Connecting = 3,
    CHAT_Connected = 4,
    CHAT_Ready = 5,
    CHAT_LoggingIn = 6,
    CHAT_InLobby = 7
};

// COnlineClient::AddressState: the service that finds the address a player has on the Internet
enum {
    ADDRESS_Failed = 0,
    ADDRESS_Off = 1,
    ADDRESS_Wanted = 2,
    ADDRESS_Connecting = 3,
    ADDRESS_Connected = 4,
    ADDRESS_Ready = 5,
    ADDRESS_InRoom = 6
};

// COnlineClient::PendingAction
enum {
    PENDING_None = 0,
    PENDING_Login = 1,
    PENDING_CdKey = 3,
    PENDING_JoinRoom = 4,
    PENDING_CreateRoom = 5
};

// COnlineClient::RequestState
enum {
    REQUEST_None = 0,
    REQUEST_EnterNewRoom = 3,
    REQUEST_RoomLists = 4,
    REQUEST_Activation = 5,
    REQUEST_Authorization = 6
};

// COnlineClient::ErrorSource: which part of the service refused
enum {
    ERRORFROM_Login = 0,
    ERRORFROM_Account = 1,
    ERRORFROM_Friends = 2,
    ERRORFROM_Lobby = 3,
    ERRORFROM_CdKey = 4
};

// What FOnlineFriendProc is told of a friend.
enum {
    FRIEND_Online = 0,
    FRIEND_Offline = 1,
    FRIEND_Playing = 2
};

// VIEW: struct FMatchSettings, to be joined with menus/match_settings.h
struct FMatchSettings : public FSessionSettings {
    FMatchSettings();                                           // 0x5c840
    FMatchSettings &operator=(const FMatchSettings &Other);     // 0x5c6d0

    BYTE unk_478[0x4b8 - 0x478];
    TCHAR HostAddress[0x200];                                   // 0x4b8
    INT HostPort;                                               // 0x8b8
    BYTE unk_8bc[0x8cc - 0x8bc];
};

// What a room's host tells the service about its match.
struct FOnlineMatch {
    UBOOL bPassword;                                            // 0x0
    FMatchSettings Settings;                                    // 0x4
    FOnlinePing Ping;                                           // 0x8d0
    char HostAddress[0x81];                                     // 0x8f0
};

// A room: one cooperative match that waits or runs.
struct FOnlineRoom {
    INT RoomId;                                                 // 0x0
    INT ServerId;                                               // 0x4
    INT GroupId;                                                // 0x8
    char Name[0x21];                                            // 0xc
    char Creator[0x10];                                         // 0x2d
    char Guest[0x10];                                           // 0x3d
    DWORD NumPlayers;                                           // 0x50
    DWORD MaxPlayers;                                           // 0x54
    INT Flags;                                                  // 0x58
    char Address[0x81];                                         // 0x5c
    char LocalAddress[0x81];                                    // 0xdd
    char Version[0x21];                                         // 0x15e
    char Game[0x21];                                            // 0x17f
    FOnlineMatch Match;                                         // 0x1a0
};

// A lobby, in which the players who look for a room meet.
struct FOnlineLobby {
    INT GroupId;                                                // 0x0
    INT ServerId;                                               // 0x4
    char Name[0x21];                                            // 0x8
    INT NumPlayers;                                             // 0x2c
    INT MaxPlayers;                                             // 0x30
};

// The room that the player asked for.
struct FOnlineRoomRequest {
    char Name[0x21];                                            // 0x0
    char Password[0x11];                                        // 0x21
    FOnlineMatch Match;                                         // 0x34
};

// The room that the player asked to enter.
struct FOnlineJoinRequest {
    INT RoomId;                                                 // 0x0
    char Password[0x11];                                        // 0x4
};

// The proof of a player's CD key.
struct FOnlineAuthorization {
    BYTE Id[0x14];
};

// What stays the same for one CD key.
struct FOnlineGlobalId {
    BYTE Id[0x10];
};

// A player whose CD key the host has checked.
struct FOnlineCheckedPlayer {
    FOnlineAuthorization Authorization;                         // 0x0
    BYTE bAnswered;                                             // 0x14
    BYTE bAccepted;                                             // 0x15
    DWORD Request;                                              // 0x18
};

// What an invited friend is sent.
struct FOnlineInvitation {
    char Sender[0x21];                                          // 0x0
    char RoomName[0x21];                                        // 0x21
    INT RoomId;                                                 // 0x44
    INT ServerId;                                               // 0x48
    char Password[0x11];                                        // 0x4c
    FOnlineMatch Match;                                         // 0x60
};

// The last error, as the menus ask for it.
struct FOnlineError {
    INT Source;
    INT Code;
};

typedef void (*FOnlineNewsProc)(void *Context, const char *UbiText, const char *GameText);
typedef void (*FOnlinePageProc)(void *Context, const char *Name, const char *Text);
typedef void (*FOnlineFriendProc)(void *Context, const char *Name, INT Status, const char *Game);
typedef void (*FOnlineNameProc)(void *Context, const char *Name);
typedef void (*FOnlineTextProc)(void *Context, const char *Text);
typedef void (*FOnlineInvitationProc)(void *Context, FOnlineInvitation *Invitation);
typedef void (*FOnlineLobbyProc)(void *Context, INT GroupId, const char *Name, INT NumPlayers);
typedef void (*FOnlineRoomProc)(void *Context, INT RoomId, INT ServerId, const char *Name,
              DWORD NumPlayers,
                                FOnlineMatch *Match, const char *Version, const char *Game);
typedef void (*FOnlineRemovedProc)(void *Context, INT GroupId, INT ServerId);
typedef void (*FOnlineMemberProc)(void *Context, const char *Name, INT GroupId, INT ServerId);
typedef void (*FOnlineLeaverProc)(void *Context, const char *Name, INT GroupId, INT ServerId);
typedef void (*FOnlineCdKeyProc)(void *Context, INT Result);

// The client.
// VIEW: also in parts in online_manager_calls.cpp, online_lobby.cpp, online_friends.cpp and
// online_match_details.cpp.
class COnlineClient : public clGLClient {
public:
    COnlineClient();                                            // 0x208aa0
    ~COnlineClient();                                           // 0x208e80

    // What the library reports: its accounts,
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

    // the friends,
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

    // the lobbies and their rooms,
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
        unsigned int MaxPlayers, unsigned int NumPlayers, unsigned int MaxVisitors,
        unsigned int NumVisitors, const char* Address, const char* LocalAddress, int Port );
    virtual void OnLobbyAdded( short Kind, const char* Name, int GroupId, int ServerId,
        int ParentId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
        const char* unk_a9, char* Info, int InfoSize, unsigned int MaxPlayers,
        unsigned int NumPlayers, int Port );
    virtual void OnRoomInfo( short Kind, const char* Name, int RoomId, int ServerId,
        int GroupId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
        const char* unk_a9, const char* Version, const char* Game, char* Info, int InfoSize,
        unsigned int MaxPlayers, unsigned int NumPlayers, unsigned int MaxVisitors,
        unsigned int NumVisitors, const char* Address, const char* LocalAddress, int Port );
    virtual void OnLobbyInfo( short Kind, const char* Name, int GroupId, int ServerId,
        int ParentId, int Flags, short unk_a6, const char* Host, const char* unk_a8,
        const char* unk_a9, char* Info, int InfoSize, unsigned int MaxPlayers,
        unsigned int NumPlayers, int Port );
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
    virtual void OnUpdateGroupSettings( unsigned char Result, int Error, int RoomId, int ServerId
        );
    virtual void OnSubmitMatchResults( unsigned char Result, int Error, int MatchId );
    virtual void OnUpdatePing( int RoomId, int ServerId, const char* Address, unsigned short Port
        );
    virtual void OnStartGame( unsigned char Result, int Error, int RoomId, int ServerId );
    virtual void OnGameReady( unsigned char Result, int Error, int RoomId, int ServerId );
    virtual void OnGameStarted( int RoomId, int ServerId, char* Info, int InfoSize, const char*
        Address, const char* LocalAddress, unsigned short Port );
    virtual void OnMemberList( int RoomId, int ServerId, const char* Name, bool bFlag );
    virtual void OnUpdateGameInfo( unsigned char Result, int Error, int RoomId, int ServerId );
    virtual void OnBanPlayer( unsigned char Result, int Error, int RoomId, int ServerId, const
        char* Name );
    virtual void OnUnbanPlayer( unsigned char Result, int Error, int RoomId, int ServerId, const
        char* Name );
    virtual void OnBannedPlayerList( int RoomId, int ServerId, const char* Name );
    virtual void OnRoomClosed( int RoomId, int ServerId, const char* Text );
    virtual void OnMatchReady( int RoomId, int ServerId );
    virtual void OnWakeUp( int ServerId );
    virtual void OnChangePlayerInfo( unsigned char Result, int Error );
    virtual void OnPlayerInfoChanged( const char* Name, char* Info, int InfoSize );
    virtual void OnGetPlayerGroup( const char* Name, int GroupId, int ServerId );
    virtual void OnPlayerStatusChanged( const char* Name, unsigned short Flags );
    virtual void OnMatchResults( int MatchId, unsigned char Result, int Error, LobbyNumberList*
        Results, int Count );

    // the stored data and the ladders.
    virtual void OnReady( unsigned char Result, int Error );
    virtual void OnLost();
    virtual void OnRead( unsigned char Result, int Error, int RequestId, char* Data, int Size );
    virtual void OnStored( unsigned char Result, int Error, int RequestId );
    virtual void OnAnswer( unsigned char Result, int Error, int RequestId );

    void Log(const char *Format, ...);                          // 0x2058c0
    bool Connect();                                             // 0x205900
    void ActivateCdKey();                                       // 0x205960
    void AuthorizeCdKey();                                      // 0x2059c0
    bool ReadServers(const char *Configuration);                // 0x205a20
    bool Disconnect();                                          // 0x205c70
    bool AskNews();                                             // 0x205d60
    void SetNewsProc(void *Context, FOnlineNewsProc Proc);      // 0x205ea0
    void Scramble(BYTE *Data, DWORD Size, const BYTE *Key, DWORD KeySize);      // 0x205ec0
    void Set23ed(const TCHAR *Text);                            // 0x206080
    void SetUserName(const TCHAR *Text);                        // 0x2060b0
    void SetUserPassword(const TCHAR *Text);                    // 0x2060e0
    void SetNewPassword(const TCHAR *Text);                     // 0x206110
    bool LeaveLobby();                                          // 0x206140
    bool GetLobby(INT *GroupId, INT *ServerId, INT *NumPlayers, char *Name);    // 0x2061a0
    bool AskLobbyInfo();                                        // 0x2061f0
    void SetRemovedProc(void *Context, FOnlineRemovedProc Proc);        // 0x206210
    void SetJoinedProc(void *Context, FOnlineMemberProc Proc);          // 0x206230
    void SetLeftProc(void *Context, FOnlineLeaverProc Proc);            // 0x206250
    void SetChatProc(void *Context, FOnlinePageProc Proc);              // 0x206270
    bool JoinRoom(INT RoomId, const char *Password);            // 0x206290
    bool LeaveRoom(INT RoomId, bool bClosed);                   // 0x2062e0
    bool StartGame();                                           // 0x2063e0
    bool FinishGame();                                          // 0x206410
    void TickChat();                                            // 0x206430
    void SetChatCallbacks();                                    // 0x206520
    bool SendChat(const char *Text);                            // 0x2065b0
    void ReceiveChat(const char *Name, const char *Text);       // 0x206660
    bool AskFriends();                                          // 0x206690
    bool AddFriend(const char *Name);                           // 0x2066a0
    bool IgnoreFriend(const char *Name);                        // 0x2066f0
    bool RemoveFriend(const char *Name);                        // 0x206740
    bool StopIgnoringFriend(const char *Name);                  // 0x206780
    bool PageFriend(const char *Name, const char *Text);        // 0x2067d0
    void SetPageProc(void *Context, FOnlinePageProc Proc);      // 0x206820
    void SetFriendProc(void *Context, FOnlineFriendProc Proc);  // 0x206840
    void SetIgnoredProc(void *Context, FOnlineNameProc Proc);           // 0x206860
    void SetFirstPageProc(void *Context, FOnlineTextProc Proc);         // 0x206880
    void SetSecondPageProc(void *Context, FOnlineTextProc Proc);        // 0x2068a0
    void SetThirdPageProc(void *Context, FOnlineTextProc Proc);         // 0x2068c0
    void SetFourthPageProc(void *Context, FOnlineTextProc Proc);        // 0x2068e0
    void SetInvitationProc(void *Context, FOnlineInvitationProc Proc);  // 0x206900
    void SendPacket(BYTE Handle, const INT *Context, const void *Data, INT Size,
                    const UbiMappedAddress *Address);           // 0x206920
    void ReceiveAddress(BYTE Handle, INT Result, const INT *Context,
                        const UbiMappedAddress *Address);       // 0x206990
    bool GreetPeer();                                           // 0x206ac0
    bool GetAddress(char *Address, _WORD *Port);                // 0x206bb0
    void SetHosting(bool bHost);                                // 0x206c20
    void GetVersion(char *Version);                             // 0x206e00
    bool KickPlayer(const TCHAR *Name);                         // 0x206e30
    bool BanPlayer(const TCHAR *Name);                          // 0x206f00
    bool GetRoom(INT *RoomId, INT *ServerId, INT *NumPlayers, char **Name,
                 FMatchSettings *Settings);                     // 0x207450
    void PublishSettings(const FMatchSettings *Settings);       // 0x2074a0
    void TickAddress();                                         // 0x207550
    // 0x2079c0
    bool CreateRoom(const TCHAR *Name, const TCHAR *Password, const FMatchSettings *Settings);
    bool JoinLobby(INT GroupId);                                // 0x207ef0
    bool AskRooms();                                            // 0x207f30
    void TickPings();                                           // 0x207fd0
    bool IsIgnored(const char *Name);                           // 0x208040
    bool InviteFriend(const char *Name);                        // 0x208090
    void Tick();                                                // 0x208580
    bool AskAllLobbies();                                       // 0x2086c0
    bool AskIgnoredNames();                                     // 0x2089d0
    void ListRooms(void *Context, FOnlineRoomProc Proc);        // 0x208f60
    void SetError(INT Source, INT Code, UBOOL bUnused);         // 0x2090d0
    bool GetLastError(FOnlineError *Error);                         // 0x2090f0
    void GetAccountErrorText(INT Code, TCHAR *Text);              // 0x209120
    void GetLoginErrorText(INT Code, TCHAR *Text);            // 0x209350
    void GetFriendsErrorText(INT Code, TCHAR *Text);            // 0x209620
    void GetLobbyErrorText(INT Code, TCHAR *Text);              // 0x209840
    void GetCdKeyErrorText(INT Code, TCHAR *Text);              // 0x209dd0
    void GetErrorText(INT Source, INT Code, TCHAR *Text);       // 0x209ec0
    void SetCdKeyCallbacks();                                   // 0x209f80
    bool ActivateWhenReady();                                   // 0x209fd0
    void SetCdKeyProc(void *Context, FOnlineCdKeyProc Proc);    // 0x209ff0
    void SetCdKey(const TCHAR *Key);                            // 0x20a010
    // 0x20a050
    void ReceiveAuthorization(const CdKeyResult &Result, const UbiAddress *From, const BYTE *Id);
    void ReceiveStatusQuestion(const UbiAddress *From, const BYTE *Id);       // 0x20a170
    char *MakeHexText(const BYTE *Bytes, INT Count);            // 0x20a1b0
    INT ParseHexDigit(const char *Text);                        // 0x20a230
    INT ParseHexDigit(const TCHAR *Text);                       // 0x20a4a0
    bool ForgetCheckedPlayers();                                // 0x20a930
    bool IsPlayerChecked(const FOnlineAuthorization *Id);       // 0x20aa30
    void AnswerCheck(DWORD Request, BYTE bAnswered, BYTE bAccepted);    // 0x20aaa0
    void ReceiveValidation(const CdKeyResult &Result, const UbiAddress *From, const BYTE *Id,
                           DWORD Status,
                           const BYTE *GlobalId);               // 0x20ab00
    FString MakeHexString(const BYTE *Bytes, INT Count);        // 0x20ac20
    void ReceiveActivation(const CdKeyResult &Result, const UbiAddress *From,
                           const BYTE *ActivationId,
                           const BYTE *InGlobalId);             // 0x20ae20
    void ParseHexString(FString Text, BYTE *Bytes);             // 0x20b1d0
    bool LoadCdKey();                                           // 0x20b550
    bool LoadActivation();                                      // 0x20b670
    bool LoadGlobalId();                                        // 0x20b770
    bool NeedsCdKey();                                          // 0x20b860
    bool CheckPlayer(const FOnlineAuthorization *Id);           // 0x20b990
    bool StopLoginThread();                                     // 0x219220
    bool StopChatThread();                                      // 0x219290
    bool StopAddressThread();                                   // 0x2192f0
    void ConnectChat();                                         // 0x219350
    void ConnectAddressService();                               // 0x2193c0
    bool DownloadServers();                                     // 0x2194e0
    bool ReadServiceHost();                                     // 0x219750
    void SendNewAccount();                                      // 0x219910
    void SendAccountLogin();                                    // 0x219980
    bool OpenRouters();                                         // 0x2199f0
    void SendWaitServerLogin();                                 // 0x219a80
    bool OpenWaitServer();                                      // 0x219af0
    bool StartLoginThread();                                    // 0x219cf0
    bool StartChatThread();                                     // 0x219d60
    bool StartAddressThread();                                  // 0x219dd0
    void TickLoginThread();                                     // 0x219e40

    bool bFriendsOpen;                                          // 0x18
    bool bLobbyOpen;                                            // 0x19
    bool unk_1a;                                                // 0x1a
    bool bListingRooms;                                         // 0x1b
    INT NumFreeRooms;                                           // 0x1c
    FOnlineRoom Room;                                           // 0x20: the one the player is in
    FOnlineLobby Lobby;                                         // 0xb34: the one the player is in
    FOnlineRoomRequest NewRoom;                                 // 0xb68
    FOnlineJoinRequest Join;                                    // 0x1510
    FOnlineNewsProc NewsProc;                                   // 0x1528
    void *NewsContext;                                          // 0x152c
    FOnlinePageProc PageProc;                                   // 0x1530
    FOnlineFriendProc FriendProc;                               // 0x1534
    FOnlineNameProc IgnoredProc;                                // 0x1538
    FOnlineTextProc FirstPageProc;                              // 0x153c: a page is a text of the
    FOnlineTextProc SecondPageProc;                             // 0x1540: service for the player
    FOnlineTextProc ThirdPageProc;                              // 0x1544
    FOnlineTextProc FourthPageProc;                             // 0x1548
    FOnlineInvitationProc InvitationProc;                       // 0x154c
    void *FriendContext;                                        // 0x1550
    void *IgnoredContext;                                       // 0x1554
    void *PageContext;                                          // 0x1558
    void *FirstPageContext;                                     // 0x155c
    void *SecondPageContext;                                    // 0x1560
    void *ThirdPageContext;                                     // 0x1564
    void *FourthPageContext;                                    // 0x1568
    void *InvitationContext;                                    // 0x156c
    FOnlineLobbyProc LobbyProc;                                 // 0x1570
    FOnlineRoomProc RoomProc;                                   // 0x1574
    FOnlineRemovedProc RemovedProc;                             // 0x1578
    FOnlineMemberProc JoinedProc;                               // 0x157c
    FOnlineLeaverProc LeftProc;                                 // 0x1580
    void *LobbyContext;                                         // 0x1584
    void *RoomContext;                                          // 0x1588
    void *RemovedContext;                                       // 0x158c
    void *JoinedContext;                                        // 0x1590
    void *LeftContext;                                          // 0x1594
    FOnlinePageProc ChatProc;                                   // 0x1598
    void *ChatContext;                                          // 0x159c
    FOnlineCdKeyProc CdKeyProc;                                 // 0x15a0
    void *CdKeyContext;                                         // 0x15a4
    std::list<FOnlineLobby> Lobbies;                            // 0x15a8
    std::list<FOnlineRoom> Rooms;                               // 0x15b4
    std::list<std::string> IgnoredNames;                        // 0x15c0
    std::list<FOnlineCheckedPlayer> CheckedPlayers;             // 0x15cc
    CCDKeyProcess *CdKeyProcess;                                // 0x15d8
    UbiAddress CdKeyServer;                                     // 0x15dc: the one in use
    CdKeyText CdKey;                                            // 0x1660
    CdKeyActivation Activation;                                 // 0x1699
    FOnlineGlobalId GlobalId;                                   // 0x16c1
    FOnlineAuthorization Authorization;                         // 0x16d1
    INT CdKeyTimeout;                                           // 0x16e8: seconds
    bool bHasCdKey;                                             // 0x16ec
    bool bHasActivation;                                        // 0x16ed
    bool bHasAuthorization;                                     // 0x16ee
    bool bNewActivation;                                        // 0x16ef: guess
    INT LoginState;                                             // 0x16f0
    INT RequestState;                                             // 0x16f4
    INT PendingAction;                                          // 0x16f8
    INT ChatState;                                              // 0x16fc
    INT AddressState;                                           // 0x1700
    UbiServer Routers[4];                                       // 0x1704
    UbiServer ChatServers[4];                                   // 0x1914
    char NumRouters;                                            // 0x1b24
    char NumChatServers;                                        // 0x1b25
    UbiServer CdKeyServers[4];                                  // 0x1b26
    char NumCdKeyServers;                                       // 0x1d36
    UbiServer AddressServers[4];                                // 0x1d38
    char NumAddressServers;                                     // 0x1f48
    UbiMappedAddress OwnAddress;                     // 0x1f4c: what the service sees, in host order
    DWORD GuestAddress;                                         // 0x1f54
    bool bAddressSent;                                            // 0x1f58
    UbiServer WaitServer;                                       // 0x1f5a: the one the router named
    char UbiNews[0x201];                                        // 0x1fde
    char GameNews[0x201];                                       // 0x21df
    FOnlineError LastError;                                     // 0x23e0
    bool bError;                                                // 0x23e8
    bool bCancelled;                                            // 0x23e9
    bool bHosting;                                              // 0x23ea
    bool bRouterOpen;                                           // 0x23eb
    bool bChangePassword;                                       // 0x23ec
    char unk_23ed[0x19];                                        // 0x23ed
    char UserName[0x10];                                        // 0x2406
    char UserPassword[0x11];                                    // 0x2416
    char NewPassword[0x11];                                     // 0x2427
    char RoomPassword[0x11];                                    // 0x2438
    char ChatName[0xa];                                         // 0x2449
    char ServiceHost[0xff];                                   // 0x2453: names the servers over HTTP
    bool bProxy;                                                // 0x2552
    char ProxyHost[0xff];                                       // 0x2553
    _WORD ProxyPort;                                            // 0x2652
    COnlinePinger Pinger;                                       // 0x2654
    bool bServerBrowser;                               // 0x2750: The All-Seeing Eye lists the match
};

extern COnlineClient *GOnlineClient;                 // 0x112238a0: for the callbacks of the library

#endif // CAMPAIGN_NETZ_ONLINE_CLIENT_H
