// versus_ubi_client.h -- the ubi.com client object the game service subsystem drives
//
// The object is 0x15a0 bytes. Class and member names are ours unless a comment says otherwise;
// offsets and sizes come from the constructor at RVA 0x171520 and from the functions around it.
#ifndef VERSUS_UBI_CLIENT_H
#define VERSUS_UBI_CLIENT_H

#include "unreal_types.h"
#include "versus_malloc.h"
#include "versus_ubi_arrays.h"
#include "versus_game_service_room.h"
#include "versus_game_service_pinger.h"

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

struct CRITICAL_SECTION {
    BYTE unk_0[0x18];
};
__declspec(dllimport) void *__stdcall CreateEventW(void *Attributes, int bManualReset,
    int bInitialState, const TCHAR *Name);
__declspec(dllimport) int __stdcall CloseHandle(void *Object);
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION *Section);
}
#pragma intrinsic(memcmp, memcpy, memset, strcpy, strlen)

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
    _WORD unk_70;                          // 0x70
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
    INT unk_18;                            // 0x18: guess: the size of the ladder
    FLOAT UpdateTime;                      // 0x1c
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

// The part of a request that asked for a page of the shown ladder.
struct FUbiLadderAnswer {
    class FLadderRows *Rows;
    INT Query;
    INT Role;                              // the columns wanted: 0 spy, 1 mercenary, or both
    INT Ladder;
};

// The part of a request that asked for the player's own standing.
struct FUbiStandingAnswer {
    BYTE unk_0[0x4 - 0x0];
    INT Query;                             // 0x4
    BYTE unk_8[0xc - 0x8];
    INT Ladder;                            // 0xc
};

// A list of rooms and the links the records hang on.
struct FRoomNode : public FRoomInfo {
    FRoomNode *Next;
    FRoomNode *Prev;
};

// A place in the list.
struct FRoomCursor {
    FRoomCursor() : Node(0) {}

    FRoomNode *Node;
};

// The list under the name versus_gameservice.h has for it.
struct FGameServiceMatchList {
    struct FGameServiceMatchNode *&Remove(struct FGameServiceMatchNode *&Node);
    void RemoveAll();
};

class FRoomList {
public:
    FRoomList() : bInitialized(0) { Init(); }
    void Init();
    FRoomNode **Add();
    FRoomNode *&Remove(FRoomNode *&Node)
    {
        FGameServiceMatchList *List = (FGameServiceMatchList *)this;
        return (FRoomNode *&)List->Remove((FGameServiceMatchNode *&)Node);
    }
    void RemoveAll() { ((FGameServiceMatchList *)this)->RemoveAll(); }
    FRoomNode *Begin() { return Current.Node = Head->Next; }
    FRoomNode *End() { return Current.Node = Head; }

    FRoomNode *Free;
    FRoomNode *Head;
    FRoomCursor Current;
    INT Count;
    INT bInitialized;
};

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

struct FUbiFriend {
    INT Status;
    INT GroupId;
    INT RoomId;
    BYTE unk_c[0x14 - 0xc];
    TCHAR Name[0x10];
};

struct FUbiBannedName {
    TCHAR Name[0x10];
};

struct FUbiInvite {
    INT RoomId;
    INT unk_4;
    INT GroupId;
    TCHAR Name[0x10];
    TCHAR Text[0x12];
};

// An invitation as the service sends it.
struct FUbiInviteHeader {
    INT RoomId;
    INT unk_4;
    INT GroupId;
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
        struct {
            INT unk_8;
            INT unk_c;
            INT unk_10;
            INT unk_14;            // UBIREQ_Group: a buffer the request owns
            INT unk_18;
        };
        FUbiLadderAnswer Ladder;
        FUbiStandingAnswer Standing;
    };

    void SetStandings(INT Query, INT Attempt, INT C, INT Ladder);
    ~FUbiRequest()
    {
        if (Type == UBIREQ_Group && unk_14) {
            GMalloc->Free((void *)unk_14);
            unk_14 = 0;
            unk_18 = 0;
        }
    }
};

// The object at 0x4bc of the client.
class FUbiStats {
public:
    FUbiStats();
    virtual ~FUbiStats();
    FString GetLanguage();
    INT ParseAddress(const ANSICHAR *Address, struct FWebAddress *Out);

    INT Friend;                    // the last one whose status changed
    INT unk_8[3];                  // the room, the group and the lobby of the player asked for
    TCHAR PlayerName[0x10];        // 0x14
    BYTE unk_34[0x38 - 0x34];
    INT unk_38[3];                 // the room, the group and the lobby of the room asked for
    INT Invite;                    // the invitation that named that room
};

// An address as the address service gives it, in host order.
struct FUbiMappedAddress {
    DWORD Address;
    _WORD Port;
};

struct FUbiAccount {
    FString Name;
    FString Password;
    _WORD Flags;
};
// The accounts own their texts.
class FUbiAccounts : public TArray<FUbiAccount> {
public:
    void Remove(INT Index, INT Count = 1);
};

// What a player tells the service about its machine.
struct FUbiPlayerInfo {
    FAuthId AuthId;
    FUbiAddress Addresses[3];
};

// One player's line in the service's report of a finished match.
struct FUbiPlayerResult {
    ANSICHAR Name[0x24];
    const FUbiMatchResult *Result;
};

class APlayerReplicationInfo;

class AGameReplicationInfo {
public:
    BYTE unk_0[0x310];
    BYTE Flags;                            // 0x310
    BYTE unk_311[0x3ac - 0x311];
    TArray<APlayerReplicationInfo *> PRIArray;     // 0x3ac
};

// The subsystem that owns the client, UGameServiceSubsystem, without its notifications.
class FUbiOwner {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void Logout(INT bSilent);
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    void ParseAuthId(FString Text, FAuthId *AuthId);
    FString FormatBytes(const void *Bytes, INT Count);

    BYTE unk_4[0x30 - 0x4];
    class FUbiClient *Client;              // 0x30
    FUbiAccounts Accounts;                 // 0x34
    INT CurrentAccount;                    // 0x40
    volatile INT unk_44;                   // 0x44: the connection thread sets it
    TArray<FRoomInfo> Rooms;               // 0x48
    class UPlayer *Player;                 // 0x54
    FString TravelOptions;                 // 0x58
    FString NewName;                       // 0x64
    FString NewPassword;                   // 0x70
    BYTE unk_7c[0x88 - 0x7c];
    AGameReplicationInfo *GameInfo;        // 0x88
    INT unk_8c;                            // 0x8c
    FLOAT unk_90;                          // 0x90
    INT unk_94;                            // 0x94
};

// The names of its notifications are those of versus_gameservice.h.
class UGameServiceSubsystem : public FUbiOwner {
public:
    void NotifyLogonEvent(INT Event);
    void NotifyMatchEvent(BYTE Event);
    void NotifyFriendEvent(BYTE Event);
    void NotifyStatEvent(BYTE Event);
    void NotifyOnLineEvent(BYTE Event);
    void NotifyCDKeyEvent(BYTE Event);
    void NotifyKickAck(BYTE bBan, const ANSICHAR *Name);
    INT SendGroup(const INT *Values, INT Count, INT Kind);
    UBOOL IsResultsTimeOver();
    void SendEmptyGroup();
    INT SendResults(BYTE bPartial);
};

// The service's own thread class; its methods are in versus_ubi_thread.cpp.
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

// The interfaces through which the service's library calls the client.
struct FUbiPlayerInfo;

class FUbiEvents0 {
public:
    virtual void LogonAnswered(BYTE Result, const ANSICHAR *Name, INT C, INT D, INT E, INT F, INT G,
        INT H, INT Reason);
    virtual void ServerAddressAnswered(BYTE Result, const ANSICHAR *Address, INT Port, INT Reason);
    virtual void ConnectAnswered(BYTE Result, INT Reason);
    virtual void ServiceLogonAnswered(BYTE Result, INT Reason);
    virtual void VirtualSlot4(INT A, INT B);
    virtual void Disconnected();
    virtual void CreateAccountAnswered(BYTE Result, INT Reason);
    virtual void ChangeAccountAnswered(BYTE Result, INT Reason);
    virtual void MessageOfTheDay(BYTE Result, const ANSICHAR *Ubi, const ANSICHAR *Game,
        INT Reason);
    virtual ~FUbiEvents0();
};
class FUbiEvents4 {
public:
    virtual void FriendServiceAnswered(BYTE Result, INT Reason);
    virtual void AddFriendAnswered(BYTE Result, INT Reason, const ANSICHAR *Name);
    virtual void RemoveFriendAnswered(BYTE Result, INT Reason, const ANSICHAR *Name);
    virtual void VirtualSlot3(INT A, INT B);
    virtual void VirtualSlot4(INT A, INT B);
    virtual void VirtualSlot5(INT A);
    virtual void NameBanned(const ANSICHAR *Name);
    virtual void VirtualSlot7(INT A, INT B, INT C);
    virtual void VirtualSlot8(INT A, INT B, INT C);
    virtual void Invited(const ANSICHAR *Name, const FUbiInviteMessage *Message, INT C);
    virtual void VirtualSlot10(INT A, INT B, INT C);
    virtual void VirtualSlot11(INT A, INT B);
    virtual void VirtualSlot12(INT A, INT B);
    virtual void FriendStatus(const ANSICHAR *Name, INT Status, INT C, INT D, INT E,
                              const ANSICHAR *Game);
    virtual void VirtualSlot14(INT A, INT B, INT C, INT D, INT E);
    virtual void VirtualSlot15(INT A, INT B, INT C, INT D, INT E);
};
class FUbiEvents8 {
public:
    virtual void LobbyServiceAnswered(BYTE Result, INT Reason);
    virtual void LobbyClosed(INT LobbyId);
    virtual void UnkFunc_10a76ae0(INT A);
    virtual void CreateRoomAnswered(BYTE Result, INT Reason, INT C, INT RoomId, INT LobbyId);
    virtual void JoinLobbyAnswered(BYTE Result, INT Reason, INT C, INT GroupId, INT LobbyId);
    virtual void JoinRoomAnswered(BYTE Result, INT Reason, INT C, INT RoomId, INT LobbyId);
    virtual void RoomAdded(INT A, const ANSICHAR *Name, INT RoomId, INT LobbyId, INT GroupId,
        INT Flags, INT G, const ANSICHAR *Host, INT I, INT J, const ANSICHAR *Version,
        const ANSICHAR *Game, const void *Info, INT InfoSize, INT MaxPlayers, INT NumPlayers,
        INT Q, INT R, const ANSICHAR *Address, const ANSICHAR *LocalAddress, INT Port);
    virtual void LobbyAdded(INT A, const ANSICHAR *Name, INT GroupId, INT LobbyId, INT E, INT F,
        INT G, INT H, INT I, INT J, INT K, INT L, INT M, INT NumPlayers, INT O);
    virtual void RoomFound(INT A, const ANSICHAR *Name, INT RoomId, INT LobbyId, INT GroupId,
        INT Flags, INT G, const ANSICHAR *Host, INT I, INT J, const ANSICHAR *Version,
        const ANSICHAR *Game, const void *Info, INT InfoSize, INT MaxPlayers, INT NumPlayers,
        INT Q, INT R, const ANSICHAR *Address, const ANSICHAR *LocalAddress, INT Port);
    virtual void LobbyUpdated(INT A, const ANSICHAR *Name, INT GroupId, INT LobbyId, INT E, INT F,
        INT G, INT H, INT I, INT J, INT K, INT L, INT M, INT NumPlayers, INT O);
    virtual void RoomNotFound(INT A, INT B, INT RoomId);
    virtual void RoomRemoved(INT RoomId, INT LobbyId);
    virtual void PlayerJoined(const ANSICHAR *Name, INT B, const INT *GroupId, INT D, INT LobbyId,
        INT F, INT G, _WORD H, const FUbiPlayerInfo *Info, INT InfoSize, INT K, _WORD Flags);
    virtual void PlayerLeft(const ANSICHAR *Name, INT RoomId, INT LobbyId);
    virtual void StartMatchAnswered(BYTE Result, INT Reason, INT C, INT D);
    virtual void VirtualSlot15(INT A, INT B, INT C, INT D, INT E);
    virtual void VirtualSlot16(INT A, INT B, INT C, INT D, INT E);
    virtual void VirtualSlot17(INT A, INT B, INT C, INT D);
    virtual void Kicked(INT RoomId, INT LobbyId, const ANSICHAR *Why);
    virtual void KickAnswered(BYTE Result, INT Reason, const ANSICHAR *Name, INT RoomId,
        INT LobbyId);
    virtual void VirtualSlot20(INT A, INT B, INT C, INT D, INT E);
    virtual void VirtualSlot21(INT A, INT B, INT C, INT D, INT E, INT F);
    virtual void LeaveLobbyAnswered(BYTE Result, INT Reason, INT GroupId, INT LobbyId);
    virtual void RoomFlagsChanged(INT RoomId, INT LobbyId, INT Flags);
    virtual void MatchStarted(INT RoomId, INT LobbyId, INT Query);
    virtual void VirtualSlot25(INT A, INT B, INT C, INT D);
    virtual void CreateMatchAnswered(INT A, INT B, INT C);
    virtual void VirtualSlot27(INT A, INT B, INT C, INT D);
    virtual void LockRoomAnswered(BYTE Result, INT Reason, INT RoomId, INT LobbyId);
    virtual void UnlockRoomAnswered(BYTE Result, INT Reason, INT RoomId, INT LobbyId);
    virtual void RoomChanged(INT RoomId, INT LobbyId, INT C, INT D, INT E, INT F, INT G);
    virtual void VirtualSlot31(INT A, INT B, INT C, INT D);
    virtual void VirtualSlot32(INT A, INT B, INT C, INT D);
    virtual void BanAnswered(BYTE Result, INT Reason, INT RoomId, INT LobbyId,
        const ANSICHAR *Name);
    virtual void VirtualSlot34(INT A, INT B, INT C, INT D, INT E);
    virtual void VirtualSlot35(INT A, INT B, INT C);
    virtual void RoomClosed(INT RoomId, INT LobbyId, INT C);
    virtual void VirtualSlot37(INT A, INT B);
    virtual void VirtualSlot38(INT A);
    virtual void VirtualSlot39(INT A, INT B);
    virtual void PlayerInfoChanged(const ANSICHAR *Name, const FUbiPlayerInfo *Info, INT Size);
    virtual void PlayerFound(const ANSICHAR *Name, INT GroupId, INT LobbyId);
    virtual void PlayerFlagsChanged(const ANSICHAR *Name, _WORD Flags);
    virtual void MatchResults(INT Query, BYTE Result, INT C, const FUbiPlayerResult *Results,
        INT Count);
};
class FUbiEventsC {
public:
    virtual void VirtualSlot0(INT A, INT B);
};
class FUbiEvents10 {
public:
    virtual void StandingsAnswered(BYTE Result, INT Reason, INT Query);
};

// The client's base class. Its routines at RVA 0x23c900 to 0x23cde0 forward to the object at
// 0x14; their names are not known.
class FUbiClientBase : public FUbiEvents0, public FUbiEvents4, public FUbiEvents8,
                       public FUbiEventsC, public FUbiEvents10 {
public:
    FUbiClientBase();
    virtual ~FUbiClientBase();
    INT UnkFunc_10b3c930();
    INT UnkFunc_10b3c960();
    INT UnkFunc_10b3c970(const ANSICHAR *Name);
    INT UnkFunc_10b3c980(const ANSICHAR *Password, const ANSICHAR *Name, INT C, INT D, INT E);
    BYTE UnkFunc_10b3ca80(const ANSICHAR *Game, INT B, INT C);
    BYTE UnkFunc_10b3c9d0(INT A, INT B);
    BYTE UnkFunc_10b3ca40();
    BYTE UnkFunc_10b3cc60(const void *Columns);
    INT UnkFunc_10b3cda0(const ANSICHAR *Game);
    INT UnkFunc_10b3c9a0(const ANSICHAR *Language);
    INT UnkFunc_10b3cab0(INT LobbyId);
    INT UnkFunc_10b3cc00(INT A, INT B);
    INT UnkFunc_10b3cb10(INT A, INT B, INT C);
    INT UnkFunc_10b3cb40(INT Query);
    INT UnkFunc_10b3cb80(INT RoomId, INT LobbyId);
    INT UnkFunc_10b3cbd0(INT RoomId, INT LobbyId, INT C, INT D, INT E, INT F);
    INT UnkFunc_10b3cd30(INT Query, INT *Ladder);
    INT UnkFunc_10b3cd40(INT Query, INT *Count);
    INT UnkFunc_10b3cd50(INT Query, INT B);
    INT UnkFunc_10b3cd60(INT Query);
    INT UnkFunc_10b3cd90(INT Query);
    INT UnkFunc_10b3c900(INT A, INT B);
    INT UnkFunc_10b3c9b0(INT A, INT B);
    INT UnkFunc_10b3ca70(INT A, INT B);
    INT UnkFunc_10b3cac0(INT GroupId, INT LobbyId, const ANSICHAR *Name, const ANSICHAR *Game,
                         INT Type, _WORD MaxPlayers, _WORD MaxVisitors, const void *Info,
                         INT InfoSize, INT K, INT L, const ANSICHAR *Password,
                         const ANSICHAR *Version, const ANSICHAR *GameVersion);
    INT UnkFunc_10b3cae0(INT GroupId, INT LobbyId, const ANSICHAR *Password, INT Flags);
    INT UnkFunc_10b3caf0(INT GroupId, INT RoomId, const ANSICHAR *Password, INT D,
                         const ANSICHAR *GameVersion, INT Flags);
    INT UnkFunc_10b3cb00(INT GroupId, INT LobbyId);
    INT UnkFunc_10b3cb30(INT GroupId, INT LobbyId);
    INT UnkFunc_10b3cb70();
    INT UnkFunc_10b3cb90(INT GroupId, INT LobbyId);
    INT UnkFunc_10b3cbc0(INT GroupId, INT LobbyId, const ANSICHAR *Name, const ANSICHAR *Reason);
    INT UnkFunc_10b3cbf0(INT GroupId, INT LobbyId);
    INT UnkFunc_10b3cc30(const void *Info, INT InfoSize);
    INT UnkFunc_10b3cc50(const ANSICHAR *Game);
    INT UnkFunc_10b3cc80(INT A, INT B);
    INT UnkFunc_10b3cc90();
    INT UnkFunc_10b3cca0(const ANSICHAR *Game, INT B, INT Ladder);
    INT UnkFunc_10b3ccc0(const ANSICHAR **Names, INT Count);
    INT UnkFunc_10b3cd20(const ANSICHAR **Columns, INT Count);
    INT UnkFunc_10b3cd70(INT Query, const ANSICHAR *Column, INT *Value);
    INT UnkFunc_10b3cd80(INT Query, const ANSICHAR *Column, ANSICHAR *Value);
    INT UnkFunc_10b3cdc0(INT A, INT B);
    bool UnkFunc_10b3c910(const ANSICHAR *Address, _WORD Port);

    void *Implementation;          // 0x14
};

struct sockaddr_in;
class UNetConnection;
class UNetDriver;

class FUbiClient : public FUbiClientBase, public FUbiThread {
public:
    FUbiClient(UGameServiceSubsystem *InOwner);
    virtual ~FUbiClient();
    void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
    void operator delete(void *Object) { GMalloc->Free(Object); }

    void SetServerPassword(const ANSICHAR *Password);
    void SetGamePassword(const ANSICHAR *Password);
    void ClearGamePassword();
    void RestoreGamePassword();
    void GetServerPassword(ANSICHAR *Password);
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
    virtual void LogonAnswered(BYTE Result, const ANSICHAR *Name, INT C, INT D, INT E, INT F, INT G,
        INT H, INT Reason);
    virtual void ServerAddressAnswered(BYTE Result, const ANSICHAR *Address, INT Port, INT Reason);
    virtual void ConnectAnswered(BYTE Result, INT Reason);
    virtual void ServiceLogonAnswered(BYTE Result, INT Reason);
    virtual void Disconnected();
    virtual void CreateAccountAnswered(BYTE Result, INT Reason);
    virtual void ChangeAccountAnswered(BYTE Result, INT Reason);
    virtual void MessageOfTheDay(BYTE Result, const ANSICHAR *Ubi, const ANSICHAR *Game,
        INT Reason);
    virtual void FriendServiceAnswered(BYTE Result, INT Reason);
    virtual void AddFriendAnswered(BYTE Result, INT Reason, const ANSICHAR *Name);
    virtual void RemoveFriendAnswered(BYTE Result, INT Reason, const ANSICHAR *Name);
    virtual void NameBanned(const ANSICHAR *Name);
    virtual void Invited(const ANSICHAR *Name, const FUbiInviteMessage *Message, INT C);
    virtual void FriendStatus(const ANSICHAR *Name, INT Status, INT C, INT D, INT E,
                              const ANSICHAR *Game);
    virtual void LobbyServiceAnswered(BYTE Result, INT Reason);
    virtual void LobbyClosed(INT LobbyId);
    virtual void UnkFunc_10a76ae0(INT A);
    virtual void CreateRoomAnswered(BYTE Result, INT Reason, INT C, INT RoomId, INT LobbyId);
    virtual void JoinLobbyAnswered(BYTE Result, INT Reason, INT C, INT GroupId, INT LobbyId);
    virtual void JoinRoomAnswered(BYTE Result, INT Reason, INT C, INT RoomId, INT LobbyId);
    virtual void RoomAdded(INT A, const ANSICHAR *Name, INT RoomId, INT LobbyId, INT GroupId,
        INT Flags, INT G, const ANSICHAR *Host, INT I, INT J, const ANSICHAR *Version,
        const ANSICHAR *Game, const void *Info, INT InfoSize, INT MaxPlayers, INT NumPlayers,
        INT Q, INT R, const ANSICHAR *Address, const ANSICHAR *LocalAddress, INT Port);
    virtual void LobbyAdded(INT A, const ANSICHAR *Name, INT GroupId, INT LobbyId, INT E, INT F,
        INT G, INT H, INT I, INT J, INT K, INT L, INT M, INT NumPlayers, INT O);
    virtual void RoomFound(INT A, const ANSICHAR *Name, INT RoomId, INT LobbyId, INT GroupId,
        INT Flags, INT G, const ANSICHAR *Host, INT I, INT J, const ANSICHAR *Version,
        const ANSICHAR *Game, const void *Info, INT InfoSize, INT MaxPlayers, INT NumPlayers,
        INT Q, INT R, const ANSICHAR *Address, const ANSICHAR *LocalAddress, INT Port);
    virtual void LobbyUpdated(INT A, const ANSICHAR *Name, INT GroupId, INT LobbyId, INT E, INT F,
        INT G, INT H, INT I, INT J, INT K, INT L, INT M, INT NumPlayers, INT O);
    virtual void RoomNotFound(INT A, INT B, INT RoomId);
    virtual void RoomRemoved(INT RoomId, INT LobbyId);
    virtual void PlayerJoined(const ANSICHAR *Name, INT B, const INT *GroupId, INT D, INT LobbyId,
        INT F, INT G, _WORD H, const FUbiPlayerInfo *Info, INT InfoSize, INT K, _WORD Flags);
    virtual void PlayerLeft(const ANSICHAR *Name, INT RoomId, INT LobbyId);
    virtual void StartMatchAnswered(BYTE Result, INT Reason, INT C, INT D);
    virtual void Kicked(INT RoomId, INT LobbyId, const ANSICHAR *Why);
    virtual void KickAnswered(BYTE Result, INT Reason, const ANSICHAR *Name, INT RoomId,
        INT LobbyId);
    virtual void LeaveLobbyAnswered(BYTE Result, INT Reason, INT GroupId, INT LobbyId);
    virtual void RoomFlagsChanged(INT RoomId, INT LobbyId, INT Flags);
    virtual void MatchStarted(INT RoomId, INT LobbyId, INT Query);
    virtual void CreateMatchAnswered(INT A, INT B, INT C);
    virtual void LockRoomAnswered(BYTE Result, INT Reason, INT RoomId, INT LobbyId);
    virtual void UnlockRoomAnswered(BYTE Result, INT Reason, INT RoomId, INT LobbyId);
    virtual void RoomChanged(INT RoomId, INT LobbyId, INT C, INT D, INT E, INT F, INT G);
    virtual void BanAnswered(BYTE Result, INT Reason, INT RoomId, INT LobbyId,
        const ANSICHAR *Name);
    virtual void RoomClosed(INT RoomId, INT LobbyId, INT C);
    virtual void PlayerInfoChanged(const ANSICHAR *Name, const FUbiPlayerInfo *Info, INT Size);
    virtual void PlayerFound(const ANSICHAR *Name, INT GroupId, INT LobbyId);
    virtual void PlayerFlagsChanged(const ANSICHAR *Name, _WORD Flags);
    virtual void MatchResults(INT Query, BYTE Result, INT C, const FUbiPlayerResult *Results,
        INT Count);
    virtual void StandingsAnswered(BYTE Result, INT Reason, INT Query);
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
    BYTE RequestMatchInfo(const ANSICHAR *Address, _WORD Port);
    void StartWaitingMatch();
    void StartMatch();
    BYTE LoadServers(const TCHAR *UserName);
    INT DownloadServers(const TCHAR *UserName, ANSICHAR *Answer, INT Size);
    void ReadServers(const ANSICHAR *Text);
    virtual DWORD Run();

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
    void StartLadderService()
    {
        if (!bUnkService4)
            bUnkService4 = UnkFunc_10b3cda0(UBI_GAME_NAME) >= 0;
    }
    INT GetLobbyGroup()
    {
        return CurrentLobby < Lobbies->Num() ? (*Lobbies)(CurrentLobby).GroupId : 0;
    }

    BYTE bThreadRunning;                   // 0x3c
    BYTE bEvents[5];                       // 0x3d
    ANSICHAR ServerPassword[0x21];         // 0x42
    ANSICHAR GamePassword[0x11];           // 0x63
    ANSICHAR SavedPassword[0x11];          // 0x74
    BYTE unk_85[0x88 - 0x85];
    INT MaxPlayers;                        // 0x88
    INT MaxVisitors;                       // 0x8c
    INT unk_90;                            // 0x90
    BYTE unk_94[0x98 - 0x94];
    INT unk_98;                            // 0x98
    BYTE unk_9c[0x4b4 - 0x9c];
    BYTE unk_4b4;                          // 0x4b4
    BYTE bAuthIdPending;                   // 0x4b5
    BYTE unk_4b6;                          // 0x4b6
    BYTE unk_4b7;                          // 0x4b7
    BYTE unk_4b8;                          // 0x4b8
    BYTE unk_4b9[0x4bc - 0x4b9];
    FUbiStats Stats;                       // 0x4bc
    FRoomList Rooms;                       // 0x504
    FRoomList FriendRooms;                 // 0x518
    BYTE unk_52c;                          // 0x52c
    BYTE unk_52d;                          // 0x52d
    BYTE unk_52e[0x530 - 0x52e];
    INT unk_530;                           // 0x530
    INT unk_534;                           // 0x534
    BYTE MatchInfo[0x10];                  // 0x538: up to Owner, for the service: 0xe8 bytes
    INT HostLevel;                         // 0x548
    BYTE unk_54c[0x5e4 - 0x54c];
    FUbiAddress HostAddress;               // 0x5e4
    INT unk_5fc;                           // 0x5fc
    BYTE unk_600[0x604 - 0x600];
    signed char HostReliability;           // 0x604: percent, or -1
    BYTE unk_605[0x614 - 0x605];
    INT unk_614;                           // 0x614
    BYTE unk_618[0x620 - 0x618];
    UGameServiceSubsystem *Owner;          // 0x620
    INT bQueryingAddresses;                // 0x624
    union {
        BYTE Services;                     // 0x628: one bit for each part of the library in use
        struct {
            BYTE bAddressService : 1;
            BYTE bUnkService1 : 1;
            BYTE bUnkService2 : 1;
            BYTE bUnkService3 : 1;
            BYTE bUnkService4 : 1;
        };
    };// 0x628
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
    INT unk_828;                           // 0x828
    INT unk_82c;                           // 0x82c
    INT CurrentLobby;                      // 0x830
    INT PreviousLobby;                     // 0x834
    INT WantedLobby;                       // 0x838
    FRoomInfo Room;                        // 0x83c
    FRoomPinger Pinger;                    // 0xc50
    INT PingerState;                       // 0xc70
    TArray<FUbiFriend> Friends;            // 0xc74
    TArray<FUbiBannedName> BannedNames;    // 0xc80
    TArray<FUbiInvite> Invites;            // 0xc8c
    BYTE unk_c98[0xca0 - 0xc98];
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
    INT unk_1578;                          // 0x1578
    INT State;                             // 0x157c
    TArray<FUbiServer> Routers;            // 0x1580
    TArray<FUbiServer> NATServers;            // 0x158c
    INT LoginState;                        // 0x1598
    INT unk_159c;                          // 0x159c
};

#endif
