// ubi_client.h -- the ubi.com client object the game service subsystem drives
//
// The object is 0x15a0 bytes. Class and member names are ours unless a comment says otherwise;
// offsets and sizes come from the constructor at RVA 0x171520 and from the functions around it. The
// includer brings TArray and FString.
#ifndef VERSUS_SERVICE_UBI_CLIENT_H
#define VERSUS_SERVICE_UBI_CLIENT_H

#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "game_service_room.h"
#include "../ubi/ubi_account.h"
#include "../ubi/gl_client.h"
#include "game_service_pinger.h"
#include "../core/windows_critical_section.h"
#include "live_events.h"

extern "C" {
__declspec(dllimport) char *__cdecl strncpy(char *Dest, const char *Src, unsigned int Count);
__declspec(dllimport) int __cdecl strncmp(const char *A, const char *B, unsigned int Count);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src, unsigned int Count);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) int __cdecl _stricmp(const char *A, const char *B);
__declspec(dllimport) int __cdecl sprintf(char *Dest, const char *Format, ...);
__declspec(dllimport) char *__cdecl _itoa(int Value, char *Dest, int Radix);
__declspec(dllimport) long __cdecl time(long *Time);
int __cdecl memcmp(const void *A, const void *B, unsigned int Count);
void *__cdecl memcpy(void *Dest, const void *Src, unsigned int Count);
void *__cdecl memset(void *Dest, int Value, unsigned int Count);
char *__cdecl strcpy(char *Dest, const char *Src);
unsigned int __cdecl strlen(const char *Text);

__declspec(dllimport) void *__stdcall CreateEventW(void *Attributes, int bManualReset,
    int bInitialState, const TCHAR *Name);
__declspec(dllimport) int __stdcall CloseHandle(void *Object);
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION *Section);
}
#pragma intrinsic(memcmp, memcpy, memset, strcpy, strlen)

// The callback for the groups of numbers that UGameServiceSubsystem::SendGroup sends.
void __stdcall OnGroupAnswer(void *UserData, unsigned int CallId, INT Result, AlgorithmValue *Items,
    INT Count);

class UGameServiceSubsystem;
struct FGsLadderInfo;

#define UBI_GAME_NAME "SPLINTERCELL3PCADVERS"
#define UBI_CD_KEY_GAME_NAME "SPLINTERCELL3PC"

struct FCriticalSection : public CRITICAL_SECTION {
    FCriticalSection() { InitializeCriticalSection(this); }
    ~FCriticalSection() { DeleteCriticalSection(this); }
};

inline void appStrncpy(TCHAR *Dest, const TCHAR *Src, INT Count)
{
    wcsncpy(Dest, Src, Count);
    Dest[Count - 1] = 0;
}
inline INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

ANSICHAR *__cdecl appToAnsi(const TCHAR *Src, ANSICHAR *Dest);
TCHAR *__cdecl appFromAnsi(const ANSICHAR *Src, TCHAR *Dest);
DOUBLE appSeconds();
void appMemcpy(void *Dest, const void *Src, INT Count);

// The identity a CD key check gives a player.
struct FAuthId {
    BYTE Bytes[20];
};

// The identity a CD key itself has; the ini file keeps it as GLOID.
struct FGlobalId {
    DWORD Words[4];
};

// An address of a player's that the room's host keeps open with packets.
struct FUbiPlayerAddress {
    INT Countdown;                 // ticks until the next packet
    DWORD Address;
    _WORD Port;
};

// The engine packs its records to 4 bytes.
#pragma pack(push, 4)
struct FUbiPlayer {
    FUbiPlayerAddress Addresses[3];        // 0x0
    FAuthId AuthId;                        // 0x24
    FGlobalId GlobalId;                    // 0x38
    TCHAR Name[0x10];                      // 0x48
    _WORD Flags;                           // 0x68
    BYTE unk_6a[0x6c - 0x6a];
    INT AuthState;                         // 0x6c: 0 refused, 1 checked, 2 waiting
    _WORD Ping;                            // 0x70: UNKNOWN_PING while it is not known
    BYTE unk_72[0x74 - 0x72];
    DOUBLE JoinTime;                       // 0x74
};
#pragma pack(pop)

// One ladder standing: the "GEN_", "SPY_" and "SEN_" columns the service keeps.
struct FUbiStanding {
    INT Level;                             // 0x0: negative while it is not known
    INT SpyScore;                          // 0x4
    INT MercenaryScore;                    // 0x8: the SEN columns
    INT Score;                             // 0xc
    INT NumGames;                          // 0x10
    INT NumDisconnections;                 // 0x14
    INT NumPlayers;                        // 0x18: the size of the ladder
    FLOAT UpdateTime;                      // 0x1c

    // Team is 0 for the spies, 1 for the mercenaries and 2 for both together.
    INT GetScore(INT Team) const { return (&SpyScore)[Team]; }
};

// One player's line of a finished match.
struct FUbiMatchResult {
    INT Level;                             // 0x0
    INT Score;                             // 0x4
    INT NumGames;                          // 0x8
    BYTE unk_c[0x18 - 0xc];
    INT SpyScore;                          // 0x18
    INT bSpy;                              // 0x1c
    BYTE unk_20[0x2c - 0x20];
    INT MercenaryScore;                    // 0x2c
    BYTE unk_30[0x40 - 0x30];
    INT NumDisconnections;                 // 0x40
};

// The part of a request that asked for the data of a group.
struct FUbiGroupAnswer {
    INT Query;
    INT Kind;
    INT Attempt;
    INT *Data;                             // the request owns it
    INT DataCount;
};

// The part of a request about a room.
struct FUbiRoomAnswer {
    INT Query;                             // 0x0
    BYTE unk_4[0x8 - 0x4];
    BYTE bCreating;                        // 0x8: guess: nothing recovered sets it
};

// The part of a request that asked for a page of the shown ladder.
struct FUbiLadderAnswer {
    class FLadderRows *Rows;
    INT Query;
    INT Role;                              // the columns wanted: 0 spy, 1 mercenary, or both
    INT Ladder;
};

// The part of a request that asked for the player's own standing.
struct FUbiStandingAnswer {
    INT Attempt;
    INT Query;                             // 0x4
    INT Standing;
    INT Ladder;                            // 0xc
};

#include "ubi_room_list.h"

// A lobby server of the service.
struct FUbiLobby {
    INT Number;                            // 0x0: from the start of its name
    INT GroupId;                           // 0x4
    INT LobbyId;                           // 0x8
    INT NumPlayers;                        // 0xc
    TCHAR Name[0x21];                      // 0x10
    BYTE unk_52[0x54 - 0x52];
    FRoomList Rooms;                       // 0x54
};

// FUbiFriend::Status
enum {
    FRIEND_Offline = 1,
    FRIEND_Playing = 11
};

struct FUbiFriend {
    INT Status;                    // FRIEND_Offline and the others
    INT LobbyId;
    INT RoomId;
    BYTE unk_c[0x14 - 0xc];
    TCHAR Name[0x10];
};

struct FUbiBannedName {
    TCHAR Name[0x10];
};

struct FUbiInvite {
    INT LobbyId;
    INT GroupId;
    INT RoomId;
    TCHAR Name[0x10];
    TCHAR Text[0x12];
};

// An invitation as the service sends it.
struct FUbiInviteHeader {
    INT LobbyId;
    INT GroupId;
    INT RoomId;
    INT Length;
};
struct FUbiInviteMessage : public FUbiInviteHeader {
    ANSICHAR Text[1];              // longer: Length characters
};

struct FUbiScore {
    TCHAR Name[0x10];
    INT Score;
    INT Level;
    INT bMercenary;
};

struct FUbiServer {
    ANSICHAR Address[0x81];
    _WORD Port;                    // 0x82
};

// What the client tells the service about its match: the part of FRoomInfo from 0x18 on.
struct FUbiMatchInfo {
    INT unk_0;                             // 0x0
    INT GameMode;                          // 0x4
    INT LadderGame;                        // 0x8
    INT MapAmateur;                        // 0xc
    INT HostLevel;                         // 0x10
    INT GameState;                         // 0x14
    INT bSpyAvailable;                     // 0x18
    INT bSentryAvailable;                  // 0x1c
    INT TimeRemaining;                     // 0x20
    ANSICHAR MapName[0x20];                // 0x24
    ANSICHAR MapPublicName[0x20];          // 0x44
    FUbiAddress LocalAddresses[3];         // 0x64
    FUbiAddress HostAddress;               // 0xac
    INT bPunkBuster;                       // 0xc4
    INT bLocked;                           // 0xc8
    signed char HostReliability;           // 0xcc: percent, or -1
    BYTE unk_cd[0xd0 - 0xcd];
    INT LevelRange;                        // 0xd0
    INT bTutorMode;                        // 0xd4
    INT bAlternateMode;                    // 0xd8
    INT bDedicated;                        // 0xdc
    INT bGamesInARow;                      // 0xe0
    INT PlayerTime;                        // 0xe4
};

// What the client waits for.
enum EUbiRequest {
    UBIREQ_Ladder = 1,             // a page of the shown ladder
    UBIREQ_Standings = 2,          // the player's own standings
    UBIREQ_CreateRoom = 3,
    UBIREQ_CreateRoomAnswer = 4,
    UBIREQ_JoinRoom = 5,
    UBIREQ_Group = 8,
    UBIREQ_Max = 9
};

// A request sent to the service and not answered yet.
struct FUbiRequest {
    INT Type;                      // EUbiRequest
    FLOAT Timeout;                 // when to stop waiting, or when to ask again
    union {                        // these are used differently by each type
        FUbiGroupAnswer Group;
        FUbiRoomAnswer Room;
        FUbiLadderAnswer Ladder;
        FUbiStandingAnswer Standing;
    };

    void SetStandings(INT Query, INT Attempt, INT C, INT Ladder);
    void SetLadder(INT Query, TArray<FGsLadderInfo> *LadderInfos, INT Role, INT GameMode)
    {
        Ladder.Rows = (class FLadderRows *)LadderInfos;
        Ladder.Query = Query;
        Ladder.Role = Role;
        Ladder.Ladder = GameMode;
    }
    void SetGroup(INT Query, INT Kind, const TArray<INT> &Data)
    {
        Group.Query = Query;
        Group.Kind = Kind;
        Group.Attempt = 0;
        Group.DataCount = Data.Num();
        if (Group.DataCount) {
            INT Size = Group.DataCount * sizeof(INT);
            Group.Data = (INT *)GMalloc->Malloc(Size, L"GAMESERVICE");
            appMemcpy(Group.Data, Data.Data, Size);
        } else {
            Group.Data = 0;
        }
    }
    ~FUbiRequest()
    {
        if (Type == UBIREQ_Group && Group.Data) {
            GMalloc->Free(Group.Data);
            Group.Data = 0;
            Group.DataCount = 0;
        }
    }
};

#include "ubi_stats.h"

// An address as the address service gives it, in host order.
struct FUbiMappedAddress {
    DWORD Address;
    _WORD Port;
};

// What a player tells the service about its machine.
struct FUbiPlayerInfo {
    FAuthId AuthId;
    FUbiAddress Addresses[3];
};

// One player's line in the service's report of a finished match.
// The service's own thread class; its methods are in service/ubi_thread.cpp.
class FUbiThread {
public:
    FUbiThread()
    {
        ThreadId = 0;
        Thread = 0;
        StackSize = 0;
        Priority = 1;
        ExitCode = 0;
        StopEvent = CreateEventW(0, 1, 0, 0);
        DoneEvent = CreateEventW(0, 1, 0, 0);
        unk_20 = 0;
    }
    virtual ~FUbiThread()
    {
        CloseHandle(Thread);
        CloseHandle(StopEvent);
        CloseHandle(DoneEvent);
    }
    virtual INT Create(BYTE bSuspended, void **OutThread);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void SetSuspended(INT bSuspended);
    virtual INT GetExitCode(DWORD *OutCode);
    virtual bool IsStopping(DWORD Milliseconds);
    virtual void SignalStop();
    virtual INT WaitForStop(DWORD Milliseconds);
    virtual INT Close();
    virtual void SetPriority(INT InPriority);
    virtual DWORD Run();

    void *StopEvent;               // 0x4
    DWORD ThreadId;                // 0x8
    void *Thread;                  // 0xc
    DWORD StackSize;               // 0x10
    void *DoneEvent;               // 0x14
    INT Priority;                  // 0x18
    DWORD ExitCode;                // 0x1c
    INT unk_20;                    // 0x20
};

struct FUbiPlayerInfo;

struct sockaddr_in;
class UNetConnection;
class UNetDriver;

// What the client is doing about a match.
enum EUbiState {
    UBISTATE_None,
    UBISTATE_Joining,              // it asks for a room of another player's
    UBISTATE_Creating,             // it asks for a room of its own
    UBISTATE_Joined,               // it is in the room and travels to the host
    UBISTATE_Hosting
};

// How far the client is with its servers.
enum EUbiLogin {
    LOGIN_None,
    LOGIN_ToRouter,                // the thread tries the routers in turn
    LOGIN_AtRouter,
    LOGIN_ToServer,                // the thread tries the server the router named
    LOGIN_AtServer,
    LOGIN_LoggedOn
};

// Why the client logs on.
enum ELogonPurpose {
    LOGONFOR_Playing,
    LOGONFOR_NewAccount,
    LOGONFOR_NewPassword
};

// The lists whose changes the script is told about.
enum EUbiList {
    UBILIST_Lobbies,
    UBILIST_Rooms,
    UBILIST_Players,
    UBILIST_Friends,
    UBILIST_BlackList,
    UBILIST_Max
};

class FUbiClient : public clGLClient, public FUbiThread {
public:
    FUbiClient(UGameServiceSubsystem *InOwner);
    virtual ~FUbiClient();
    void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }

    void SetRoomName(const ANSICHAR *Name);
    void SetGamePassword(const ANSICHAR *Password);
    void ClearGamePassword();
    void RestoreGamePassword();
    void GetRoomName(ANSICHAR *Name);
    void GetSavedPassword(ANSICHAR *Password);
    void GetGamePassword(ANSICHAR *Password);

    INT GetAuthState(FString AuthIdText);
    BYTE DisconnectCDKey(const FAuthId *AuthId);
    void AnswerAuthState(INT Unused, const FAuthId *AuthId);
    void RefuseCDKey(const FAuthId *AuthId, INT Reason);
    void CheckWaitingCDKeys();
    void GetAuthId(FAuthId *AuthId);
    void SetAuthId(const FAuthId *AuthId);
    void SetPlayerGlobalId(const FAuthId *AuthId, const FGlobalId *GlobalId);
    BYTE GetPlayerGlobalId(FString Name, FGlobalId *GlobalId);
    void CheckCDKey(const FAuthId *AuthId);
    FString GetGlobalIdText();
    void Crypt(void *Data, const void *Key, DWORD Length, DWORD KeyLength);
    void SaveCDKey();
    BYTE LoadCDKey();
    void ActivateCDKey(FString Key, BYTE bRenew);
    void AuthorizeServerCDKey();
    void UnkFunc_10a78ca0(BYTE bSet);
    BYTE AuthorizeCDKey(BYTE bServer);

    void ReadStanding(const FUbiStandingAnswer *Answer);
    void ReadLadderRow(const FUbiLadderAnswer *Answer, INT Row);
    void AddMatchResult(INT Ladder, const FUbiMatchResult *Result);
    void UpdateHostStanding();
    void RequestStandings(INT Ladder, INT Attempt);
    void AddStandingsRequest(INT Query, INT Attempt, INT C, INT Ladder);
    void AddCreateRoomRequest(INT Query);
    void Tick();
    virtual void OnPlayerInfo(BYTE Result, const ANSICHAR *Name, const ANSICHAR *Second,
        const ANSICHAR *Third, const ANSICHAR *Fourth, const ANSICHAR *Fifth, const ANSICHAR *Sixth,
        const ANSICHAR *Seventh, INT Reason);
    virtual void OnJoinWaitModule(BYTE Result, const ANSICHAR *Address, _WORD Port, INT Reason);
    virtual void OnLogin(BYTE Result, INT Reason);
    virtual void OnLoginWaitModule(BYTE Result, INT Reason);
    virtual void OnRouterLost();
    virtual void OnNewUserRequest(BYTE Result, INT Reason);
    virtual void OnModifyUser(BYTE Result, INT Reason);
    virtual void OnMessageOfTheDay(BYTE Result, const ANSICHAR *Ubi, const ANSICHAR *Game,
        INT Reason);
    virtual void OnLoginFriends(BYTE Result, INT Reason);
    virtual void OnAddFriend(BYTE Result, INT Reason, const ANSICHAR *Name);
    virtual void OnDelFriend(BYTE Result, INT Reason, const ANSICHAR *Name);
    virtual void OnIgnoreFriend(const ANSICHAR *Name);
    virtual void OnPeerMsg(const ANSICHAR *Name, void *Info, unsigned int InfoSize);
    virtual void OnUpdateFriend(const ANSICHAR *Name, INT Status, const ANSICHAR *SecondText,
        INT Second, INT Third, const ANSICHAR *Game);
    virtual void OnLobbyLogin(BYTE Result, INT Reason);
    virtual void OnLobbyServerLeft(INT LobbyId);
    virtual void OnDisconnected();
    virtual void OnCreateRoom(BYTE Result, INT Reason, const ANSICHAR *Name, INT RoomId,
        INT LobbyId);
    virtual void OnJoinLobby(BYTE Result, INT Reason, const ANSICHAR *Name, INT GroupId,
        INT LobbyId);
    virtual void OnJoinRoom(BYTE Result, INT Reason, const ANSICHAR *Name, INT RoomId, INT LobbyId);
    virtual void OnRoomAdded(_WORD Kind, const ANSICHAR *Name, INT RoomId, INT LobbyId, INT GroupId,
        INT Flags, _WORD unk_a6, const ANSICHAR *Host, const ANSICHAR *unk_a8,
        const ANSICHAR *unk_a9, const ANSICHAR *Version, const ANSICHAR *Game, ANSICHAR *Info,
        INT InfoSize, INT MaxPlayers, INT NumPlayers, INT MaxVisitors, INT NumVisitors,
        const ANSICHAR *Address, const ANSICHAR *LocalAddress, INT Port);
    virtual void OnLobbyAdded(_WORD Kind, const ANSICHAR *Name, INT GroupId, INT LobbyId,
        INT ParentId, INT Flags, _WORD unk_a6, const ANSICHAR *Host, const ANSICHAR *unk_a8,
        const ANSICHAR *unk_a9, ANSICHAR *Info, INT InfoSize, INT MaxPlayers, INT NumPlayers,
        INT Port);
    virtual void OnRoomInfo(_WORD Kind, const ANSICHAR *Name, INT RoomId, INT LobbyId, INT GroupId,
        INT Flags, _WORD unk_a6, const ANSICHAR *Host, const ANSICHAR *unk_a8,
        const ANSICHAR *unk_a9, const ANSICHAR *Version, const ANSICHAR *Game, ANSICHAR *Info,
        INT InfoSize, INT MaxPlayers, INT NumPlayers, INT MaxVisitors, INT NumVisitors,
        const ANSICHAR *Address, const ANSICHAR *LocalAddress, INT Port);
    virtual void OnLobbyInfo(_WORD Kind, const ANSICHAR *Name, INT GroupId, INT LobbyId,
        INT ParentId, INT Flags, _WORD unk_a6, const ANSICHAR *Host, const ANSICHAR *unk_a8,
        const ANSICHAR *unk_a9, ANSICHAR *Info, INT InfoSize, INT MaxPlayers, INT NumPlayers,
        INT Port);
    virtual void OnGetGroupInfo(BYTE Result, INT Error, INT RoomId);
    virtual void OnGroupRemoved(INT RoomId, INT LobbyId);
    virtual void OnPlayerJoined(const ANSICHAR *Name, bool bFlag, INT *GroupId, _WORD Count,
        INT LobbyId, const ANSICHAR *Address, const ANSICHAR *LocalAddress, _WORD Ping,
        ANSICHAR *Info, INT InfoSize, bool bSingle, _WORD Flags);
    virtual void OnPlayerLeft(const ANSICHAR *Name, INT RoomId, INT LobbyId);
    virtual void OnStartMatch(BYTE Result, INT Reason, INT RoomId, INT ServerId);
    virtual void OnKicked(INT RoomId, INT LobbyId, const ANSICHAR *Why);
    virtual void OnKickPlayer(BYTE Result, INT Reason, const ANSICHAR *Name, INT RoomId,
        INT LobbyId);
    virtual void OnLeaveGroup(BYTE Result, INT Reason, INT GroupId, INT LobbyId);
    virtual void OnGroupConfigUpdate(INT RoomId, INT LobbyId, INT Flags);
    virtual void OnMatchStarted(INT RoomId, INT LobbyId, INT Query);
    virtual void OnSubmitMatchResults(BYTE Result, INT Error, INT MatchId);
    virtual void OnStartGame(BYTE Result, INT Reason, INT RoomId, INT LobbyId);
    virtual void OnGameReady(BYTE Result, INT Reason, INT RoomId, INT LobbyId);
    virtual void OnGameStarted(INT RoomId, INT LobbyId, ANSICHAR *Info, INT InfoSize,
        const ANSICHAR *Address, const ANSICHAR *LocalAddress, _WORD Port);
    virtual void OnBanPlayer(BYTE Result, INT Reason, INT RoomId, INT LobbyId,
        const ANSICHAR *Name);
    virtual void OnRoomClosed(INT RoomId, INT LobbyId, const ANSICHAR *Text);
    virtual void OnPlayerInfoChanged(const ANSICHAR *Name, ANSICHAR *Info, INT Size);
    virtual void OnGetPlayerGroup(const ANSICHAR *Name, INT GroupId, INT LobbyId);
    virtual void OnPlayerStatusChanged(const ANSICHAR *Name, _WORD Flags);
    virtual void OnMatchResults(INT Query, BYTE Result, INT Error, LobbyNumberList *Results,
        INT Count);
    virtual void OnAnswer(BYTE Result, INT Reason, INT Query);

    // The answers the game does not listen to.
    virtual void OnSystemPage(INT Number, const ANSICHAR *Text) {}
    virtual void OnAddIgnoreFriend(INT Status, const ANSICHAR *Name) {}
    virtual void OnDelIgnoreFriend(INT Status, const ANSICHAR *Name) {}
    virtual void OnIgnoreList(INT Status) {}
    virtual void OnPager(const ANSICHAR *First, const ANSICHAR *Second, const ANSICHAR *Third) {}
    virtual void OnPagePlayer(BYTE Result, INT Error, const ANSICHAR *Name) {}
    virtual void OnPeerPlayer(BYTE Result, INT Error, const ANSICHAR *Name) {}
    virtual void OnChangeFriend(BYTE Result, INT Error) {}
    virtual void OnStatusChange(BYTE Result, INT Error) {}
    virtual void OnSearchPlayer(BYTE Result, INT Error, const ANSICHAR *Name, INT Number,
        const ANSICHAR *SecondText) {}
    virtual void OnMessage98(BYTE Result, INT Error, const ANSICHAR *First,
        const ANSICHAR *Second, const ANSICHAR *Third) {}
    virtual void OnNewMaster(BYTE Result, INT Error, const ANSICHAR *Name, INT RoomId,
        INT LobbyId) {}
    virtual void OnMasterChanged(INT RoomId, INT LobbyId, const ANSICHAR *Name,
        const ANSICHAR *Address, const ANSICHAR *LocalAddress) {}
    virtual void OnFinishMatch(_WORD Result, INT First, INT Second, INT LobbyId) {}
    virtual void OnGetParentGroupId(BYTE Result, INT Error, INT GroupId, INT LobbyId,
        INT ParentId) {}
    virtual void OnMessage2e(_WORD Result, INT First, ANSICHAR *Block, INT BlockSize, INT Second,
        INT LobbyId) {}
    virtual void OnUpdateGroupSettings(BYTE Result, INT Error, INT RoomId, INT LobbyId) {}
    virtual void OnUpdatePing(INT RoomId, INT LobbyId, const ANSICHAR *Address, _WORD Port) {}
    virtual void OnMemberList(INT RoomId, INT LobbyId, const ANSICHAR *Name, bool bFlag) {}
    virtual void OnUpdateGameInfo(BYTE Result, INT Error, INT RoomId, INT LobbyId) {}
    virtual void OnUnbanPlayer(BYTE Result, INT Error, INT RoomId, INT LobbyId,
        const ANSICHAR *Name) {}
    virtual void OnBannedPlayerList(INT RoomId, INT LobbyId, const ANSICHAR *Name) {}
    virtual void OnMatchReady(INT RoomId, INT LobbyId) {}
    virtual void OnWakeUp(INT LobbyId) {}
    virtual void OnChangePlayerInfo(BYTE Result, INT Error) {}
    virtual void OnReady(BYTE Result, INT Error) {}
    virtual void OnLost() {}
    virtual void OnRead(BYTE Result, INT Error, INT RequestId, ANSICHAR *Data, INT Size) {}
    virtual void OnStored(BYTE Result, INT Error, INT RequestId) {}

    void ConfirmPlayers();
    void ReadRoomStatus();
    void JoinFailed(_WORD Reason);
    void EnterRoom();
    void TickRequests();
    void TickStandings();
    void CreateRoomFailed();

    BYTE StartAddressService();
    void StopAddressService();
    void TickAddressQueries();
    void ResetAddressQueries();
    BYTE QueryAddress(INT Slot, INT Lobby);
    void AddressAnswered(BYTE Handle, INT Result, const INT *Slot,
                         const FUbiMappedAddress *Address);
    void PacketReceived(const struct FUbiHolePacket *Packet, INT Size, UNetConnection *Connection,
                        const sockaddr_in *Sender);
    BYTE OpenConnection(const TCHAR *Address, _WORD Port);
    INT FindLocalAddress(INT Slot);
    void JoinLobbyToHost(INT Lobby);
    void JoinLobby(INT Lobby);
    void LeaveRoom();
    INT FindLobby(INT LobbyId, INT GroupId);
    void JoinMatch(INT Group, INT Lobby, INT Match, INT bKnown);
    void SendAddresses();
    void CreateRoom();
    void JoinRoom();
    void NotifyOnLineEvent(INT Event);
    BYTE StartThread();
    void StopThread();
    BYTE StartConnecting(const ANSICHAR *Address, _WORD Port);
    void StartWaitingMatch();
    void StartMatch();
    BYTE LoadServers(const TCHAR *UserName);
    INT DownloadServers(const TCHAR *UserName, ANSICHAR *Answer, INT Size);
    void ReadServers(const ANSICHAR *Text);
    virtual DWORD Run();

    // The share of the last matches the player finished, or -1 while there are fewer than ten.
    INT GetFinishedPercent()
    {
        INT Started = Standings[0].NumGames;
        INT Finished = Started - Standings[0].NumDisconnections;
        return Started >= 10 ? Finished * 100 / Started : -1;
    }
    // The place in the lobby list of the lobby with these two numbers, or -1.
    INT GetLobbyIndex(INT GroupId, INT LobbyId)
    {
        for (INT i = 0; i < Lobbies->Num(); i++)
            if (GroupId == (*Lobbies)(i).GroupId && LobbyId == (*Lobbies)(i).LobbyId)
                return i;
        return -1;
    }
    UBOOL IsLoggedOn() { return LoginState == LOGIN_LoggedOn; }
    void SetLadder(INT Team, INT GameMode)
    {
        LadderGameMode = GameMode;
        LadderTeam = Team;
    }
    UBOOL IsLoggedOff() { return LoginState == LOGIN_AtRouter; }
    INT GetLogonPurpose() { return LogonPurpose; }
    UBOOL IsConnecting() { return LoginState == LOGIN_ToRouter || LoginState == LOGIN_ToServer; }

    void NotifyMatchEvent(BYTE Event);
    void ConnectionFailed();
    void SetRoom(const FRoomInfo &Match);
    static void AddLog(INT Id);
    void AddLadderRequest(INT Id, TArray<FGsLadderInfo> *LadderInfos, INT Team, INT GameMode);
    void AddGroupRequest(INT Id, INT Kind, const TArray<INT> &Data);
    FString GetLobbyName(INT Index);
    FString GetUbiMOTD();
    FString GetGameMOTD();
    void Reset();

    // The number of the lobby the player is in.
    INT GetLobbyId()
    {
        return CurrentLobby < Lobbies->Num() ? (*Lobbies)(CurrentLobby).LobbyId : 0;
    }
    void ClearLobbies();
    void SwapLobbies()
    {
        if (Lobbies == &LobbiesA) {
            Lobbies = &LobbiesB;
            NextLobbies = &LobbiesA;
        } else {
            Lobbies = &LobbiesA;
            NextLobbies = &LobbiesB;
        }
    }
    void StartAlgorithms()
    {
        if (!bAlgorithmService)
            bAlgorithmService = OpenAlgorithms(UBI_GAME_NAME) >= 0;
    }
    INT GetLobbyGroup()
    {
        return CurrentLobby < Lobbies->Num() ? (*Lobbies)(CurrentLobby).GroupId : 0;
    }

    BYTE bThreadRunning;                   // 0x3c
    BYTE bListChanged[UBILIST_Max];        // 0x3d: told to the script by the next Tick
    ANSICHAR RoomName[0x21];         // 0x42
    ANSICHAR GamePassword[0x11];           // 0x63
    ANSICHAR SavedPassword[0x11];          // 0x74
    BYTE unk_85[0x88 - 0x85];
    INT MaxPlayers;                        // 0x88
    INT MaxVisitors;                       // 0x8c
    INT CreatedRoomId;                     // 0x90
    BYTE unk_94[0x98 - 0x94];
    INT CreatedLobbyId;                    // 0x98
    BYTE unk_9c[0x4b4 - 0x9c];
    BYTE bMessageOfTheDayReceived;         // 0x4b4: the script has yet to be told
    BYTE bAuthIdPending;                   // 0x4b5
    BYTE unk_4b6;                          // 0x4b6
    BYTE bJoinMatchAfterLobby;             // 0x4b7
    BYTE bRoomLeft;                        // 0x4b8
    BYTE unk_4b9[0x4bc - 0x4b9];
    FUbiStats Stats;                       // 0x4bc
    FRoomList Rooms;                       // 0x504
    FRoomList FriendRooms;                 // 0x518
    BYTE bJoinFriend;                      // 0x52c: the player follows a friend to Stats.FriendRoom
    // 0x52d: the player accepts the invitation to Stats.InviteRoom
    BYTE bJoinInvite;
    BYTE unk_52e[0x530 - 0x52e];
    INT HostedRoomId;                      // 0x530
    INT HostedLobbyId;                     // 0x534
    FUbiMatchInfo MatchInfo;               // 0x538
    UGameServiceSubsystem *Owner;          // 0x620
    INT bQueryingAddresses;                // 0x624
    union {
        BYTE Services;                     // 0x628: one bit for each part of the library in use
        struct {
            BYTE bAddressService : 1;
            BYTE bLobbyService : 1;
            BYTE bFriendService : 1;
            BYTE bLadderService : 1;
            BYTE bAlgorithmService : 1;
        };
    };
    BYTE unk_629[0x62c - 0x629];
    TArray<FUbiPlayer> Players;            // 0x62c
    TArray<FUbiPlayer> RecentPlayers;      // 0x638
    FAuthId AuthId;                        // 0x644: the identity of this machine's own key
    FUbiAddress OwnAddresses[3];           // 0x658
    INT QueryTime;                         // 0x6a0
    BYTE QueryHandles[4];                  // 0x6a4: these four begin with slot -1
    FRoomInfo *QueryRoom;                  // 0x6a8
    DWORD QueryRetries[4];                 // 0x6ac
    FUbiAddress QueriedAddresses[3];       // 0x6bc
    INT NumQueries;                        // 0x704
    FUbiAddress JoinAddress;               // 0x708
    INT QuerySlots[4];                     // 0x720
    UNetDriver *AddressDriver;             // 0x730
    void *CDKeyClient;                     // 0x734: made by the CD key library
    ANSICHAR CDKey[0x18];                  // 0x738
    FGlobalId ActivationId;                // 0x750
    FGlobalId GlobalId;                    // 0x760
    FUbiServer CDKeyServer;                // 0x770
    BYTE bRenewing;                        // 0x7f4
    BYTE bAuthorizingServer;               // 0x7f5
    BYTE unk_7f6[0x7f8 - 0x7f6];
    DWORD DisconnectedPlayers;             // 0x7f8: one bit for each player
    TArray<FUbiScore> Scores;              // 0x7fc
    TArray<FUbiLobby> *Lobbies;            // 0x808
    TArray<FUbiLobby> *NextLobbies;        // 0x80c
    TArray<FUbiLobby> LobbiesA;            // 0x810
    TArray<FUbiLobby> LobbiesB;            // 0x81c
    INT bRefillLobbies;                    // 0x828: the next lobby begins a new list
    INT bInRoom;                           // 0x82c
    INT CurrentLobby;                      // 0x830
    INT PreviousLobby;                     // 0x834
    INT WantedLobby;                       // 0x838
    FRoomInfo Room;                        // 0x83c
    FRoomPinger Pinger;                    // 0xc50
    INT PingerState;                       // 0xc70
    TArray<FUbiFriend> Friends;            // 0xc74
    TArray<FUbiBannedName> BannedNames;    // 0xc80
    TArray<FUbiInvite> Invites;            // 0xc8c
    INT LadderTeam;                        // 0xc98
    INT LadderGameMode;                    // 0xc9c
    INT LadderSizes[1];                    // 0xca0: rows of each ladder, or -1
    FUbiStanding Standings[1];             // 0xca4
    TArray<FUbiRequest> Requests;          // 0xcc4
    INT unk_cd0;                           // 0xcd0
    TCHAR UbiMOTD[0x201];                  // 0xcd4
    TCHAR GameMOTD[0x201];                 // 0x10d6
    FCriticalSection ThreadSection;        // 0x14d8
    BYTE unk_14f0[0x14f4 - 0x14f0];
    _WORD ThreadPort;                      // 0x14f4
    ANSICHAR ThreadAddress[0x81];          // 0x14f6
    BYTE unk_1577[0x1578 - 0x1577];
    INT ConnectStartTime;                  // 0x1578: in seconds, 0 while nothing is under way
    INT State;                             // 0x157c: EUbiState
    TArray<FUbiServer> Routers;            // 0x1580
    TArray<FUbiServer> NATServers;         // 0x158c
    INT LoginState;                        // 0x1598: EUbiLogin
    INT LogonPurpose;                      // 0x159c: ELogonPurpose
};
// FUbiClient::ClearLobbies
inline void FUbiClient::ClearLobbies()
{
    Pinger.RemoveAllRooms();
    // BUG: the comparison is the wrong way round, so no list is ever cleared.
    for (INT i = 0; i > Lobbies->Num(); i++)
        (*Lobbies)(i).Rooms.RemoveAll();
}

#endif
