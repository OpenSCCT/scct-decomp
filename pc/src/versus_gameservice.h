// versus_gameservice.h -- UGameServiceSubsystem and the ubi.com client object it drives
//
// The virtual functions of UMatchmakingSubsystem are named after the natives of
// SBase.SXBoxLiveRef that call them, where the class's script order or its operands identify
// them; the names are invented otherwise. Everything about FGameServiceClient is invented except
// its offsets.
#ifndef VERSUS_GAMESERVICE_H
#define VERSUS_GAMESERVICE_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" __declspec(dllimport) char *__cdecl strncpy(char *Dest, const char *Src,
                                                        unsigned int Count);
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, unsigned int Count);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src,
                                                         unsigned int Count);
extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char *A, const char *B);
extern "C" _WORD __stdcall ntohs(_WORD Net);
extern "C" char *__cdecl strcpy(char *Dest, const char *Src);
extern "C" unsigned int __cdecl strlen(const char *Text);
extern "C" void *__cdecl memcpy(void *Dest, const void *Src, unsigned int Count);
extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(strcpy, strlen, memcpy, memset)

struct FGuid;
struct FFrame;
class FArchive;
class AGameReplicationInfo;
class APlayerReplicationInfo;
class ASObjective;
class USXBoxLiveRef;
class UFunction;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void *appMalloc(DWORD Count, const TCHAR *Tag) { return GMalloc->Malloc(Count, Tag); }
inline void *appRealloc(void *Original, DWORD Count, const TCHAR *Tag)
{
    return GMalloc->Realloc(Original, Count, Tag);
}

// The engine's names for the string routines of the C library
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }
inline void appStrncpy(TCHAR *Dest, const TCHAR *Src, INT Count)
{
    wcsncpy(Dest, Src, Count);
    Dest[Count - 1] = 0;
}

inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
ANSICHAR *__cdecl appToAnsi(const TCHAR *Src, ANSICHAR *Dest);
TCHAR *__cdecl appFromAnsi(const ANSICHAR *Src, TCHAR *Dest);
DOUBLE __cdecl appSeconds();
void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Fmt, ...);

extern const TCHAR FArray_ProtectedCstorTag[];

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (ArrayMax)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, FArray_ProtectedCstorTag);
        else
            Data = 0;
    }
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
    }
    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT ElementSize, INT Count);
    void Insert(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack)
    {
        ArrayNum = 0;
        if (Slack) {
            if (ArrayMax != Slack) {
                ArrayMax = Slack;
                if (!Data)
                    Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
                else
                    Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
            }
        } else if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

// A dynamic array of T.
template<class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(INT InNum) : FArray(InNum, sizeof(T)) {}
    ~TArray();

    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    void Insert(INT Index, INT Count = 1) { FArray::Insert(Index, Count, sizeof(T)); }
    void InsertItem(INT Index, const T &Item)
    {
        FArray::Insert(Index, 1, sizeof(T));
        (*this)(Index) = Item;
    }
    void Remove(INT Index, INT Count = 1);
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    void Reset();
    INT AddItem(const T &Item)
    {
        INT Index = FArray::Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
    void Empty(INT Slack = 0) { FArray::Empty(sizeof(T), Slack); }
};

template<class T> inline void TArray<T>::Remove(INT Index, INT Count)
{
    FArray::Remove(Index, Count, sizeof(T));
}

// Destroys the elements and keeps the storage.
template<class T> void TArray<T>::Reset()
{
    for (INT i = 0; i < ArrayNum; i++)
        (*this)(i).~T();
    ArrayNum = 0;
}

// A dynamic string: an array of TCHAR that includes the terminating zero.
class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const FString &Other);
    FString(const TCHAR *In);
    FString(const ANSICHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    UBOOL operator!=(const FString &Other) const;
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }
    void Empty() { FArray::Empty(sizeof(TCHAR), 0); }
};

// An index into the engine's name table.
class FName {
public:
    INT Index;
    FName() {}
    FName(INT InIndex) : Index(InIndex) {}
};

class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

// Core.Object: 0x28 bytes, 22 virtual functions
class UObject : public FUnknown {
public:
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);
    virtual void ProcessDelegate(FName DelegateName, void *Delegate, void *Parms, void *Result);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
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

    INT           Index;
    BYTE          unk_8[0x18];
    FName         Name;
    class UClass *Class;

    UFunction *FindFunctionChecked(FName InName, INT Global);
};

class UStruct : public UObject {
public:
    UStruct *SuperStruct;
};
class UClass : public UStruct {
};

// Object, if it is of class T or of a class made from it.
template<class T> T *Cast(UObject *Object)
{
    if (Object)
        for (UStruct *C = Object->Class; C; C = C->SuperStruct)
            if (C == &T::PrivateStaticClass)
                return (T *)Object;
    return 0;
}

class FArchive {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual FArchive &operator<<(UObject *&Object);
};

// Object.GsLadderInfo: one row of a ladder; the name comes first.
struct FGsLadderInfo {
    FString Name;
    BYTE    unk_c[0x60];
};

// A saved account: two strings and a flag.
struct FGameServiceAccount {
    FString Name;
    FString Password;
    _WORD   Flags;      // bit 0: the password is not kept
};

// A match the master server listed.
struct FGameServiceMatch {
    INT      unk_0;
    INT      unk_4;
    INT      unk_8;
    INT      unk_c;
    INT      unk_10;
    BYTE     unk_14[0x4];
    INT      unk_18;
    INT      unk_1c;
    INT      unk_20;
    BYTE     unk_24[0x4];
    INT      unk_28;
    BYTE     unk_2c[0x10];
    ANSICHAR unk_3c[0x20];
    ANSICHAR unk_5c[0x7c];
    _WORD    unk_d8;
    BYTE     unk_da[0x2];
    INT      unk_dc;
    INT      unk_e0;
    BYTE     unk_e4[0x4];
    INT      unk_e8;
    INT      unk_ec;
    INT      unk_f0;
    BYTE     unk_f4[0x4];
    INT      unk_f8;
    INT      unk_fc;
    TCHAR    unk_100[0x146];
    TCHAR    unk_38c[0x44];
};

// One player's line of the last match's results.
struct FGameServiceResult {
    TCHAR Name[0x10];
    INT   unk_20;
    INT   unk_24;
    INT   unk_28;
    FLOAT unk_2c;
    INT   unk_30;
    INT   unk_34;
    INT   unk_38;
    INT   unk_3c;
    INT   unk_40;
};

// A listed match in one of the two circular lists of FGameServiceMatchList.
struct FGameServiceMatchNode : public FGameServiceMatch {
    FGameServiceMatchNode *Next;
    FGameServiceMatchNode *Prev;

    void Unlink()
    {
        Prev->Next = Next;
        Next->Prev = Prev;
        Next = 0;
        Prev = 0;
    }
    void LinkBefore(FGameServiceMatchNode *Node)
    {
        Next = Node;
        Prev = Node->Prev;
        Prev->Next = this;
        Node->Prev = this;
    }
};

// The matches of a lobby. Used is the list of the matches there are, Free the nodes to reuse;
// both are nodes that hold no match.
struct FGameServiceMatchList {
    FGameServiceMatchNode *Free;
    FGameServiceMatchNode *Used;
    FGameServiceMatchNode *Current;
    INT                    Count;

    FGameServiceMatchNode *Begin() { return Used->Next; }
    FGameServiceMatchNode *End() { return Current = Used; }
    // Moves a match to the free list and Node to the match after it.
    FGameServiceMatchNode *&Remove(FGameServiceMatchNode *&Node)
    {
        if (Node != Used) {
            FGameServiceMatchNode *Removed = Node;
            Node = Node->Next;
            Removed->Unlink();
            Count--;
            Removed->LinkBefore(Free);
        }
        return Node;
    }
    void RemoveAll();
};

// A lobby server of the service.
struct FGameServiceLobby {
    BYTE                  unk_0[0x4];
    INT                   unk_4;
    INT                   unk_8;
    INT                   unk_c;
    TCHAR                 Name[0x22];
    FGameServiceMatchList Matches;
    BYTE                  unk_64[0x4];
};

struct FGameServiceFriend {
    INT   unk_0;
    BYTE  unk_4[0x4];
    INT   unk_8;
    BYTE  unk_c[0x8];
    TCHAR Name[0x10];
};

struct FGameServicePlayer {
    BYTE  unk_0[0x48];
    TCHAR Name[0x10];
    BYTE  unk_68[0x14];
};

struct FGameServiceBannedName {
    TCHAR Name[0x10];
};

struct FGameServiceInvite {
    INT   unk_0;
    INT   unk_4;
    INT   unk_8;
    TCHAR Sender[0x10];
    TCHAR Password[0x12];
};

struct FGameServiceScore {
    TCHAR Name[0x10];
    INT   unk_20;
    INT   unk_24;
    BYTE  unk_28[0x4];
};

// What the client waits for; FGameServiceRequest::Type.
enum {
    REQUEST_Ladder = 1,
    REQUEST_Group  = 8
};

// A request sent to the service and not answered yet.
struct FGameServiceRequest {
    INT   Type;
    FLOAT Timeout;
    INT   unk_8;
    INT   unk_c;
    INT   unk_10;
    INT  *unk_14;
    INT   unk_18;

    ~FGameServiceRequest()
    {
        if (Type == REQUEST_Group && unk_14) {
            GMalloc->Free(unk_14);
            unk_14 = 0;
            unk_18 = 0;
        }
    }
    void SetLadder(INT Id, TArray<FGsLadderInfo> *LadderInfos, INT Team, INT GameMode)
    {
        unk_8 = (INT)LadderInfos;
        unk_c = Id;
        unk_10 = Team;
        unk_14 = (INT *)GameMode;
    }
    void SetGroup(INT Id, INT Kind, const TArray<INT> &Data)
    {
        unk_8 = Id;
        unk_c = Kind;
        unk_10 = 0;
        unk_18 = Data.Num();
        if (unk_18) {
            INT Size = unk_18 * sizeof(INT);
            unk_14 = (INT *)GMalloc->Malloc(Size, L"GAMESERVICE");
            appMemcpy(unk_14, Data.Data, Size);
        } else {
            unk_14 = 0;
        }
    }
};

struct FGameServiceAddress {
    ANSICHAR Text[0x10];
    DWORD    Address;
    _WORD    Port;
};

// The object that times the hosts of the listed matches: see versus_game_service_pinger.h.
class FRoomPinger {
public:
    void RemoveAllRooms();

    TArray<INT> Entries;
    BYTE        unk_c[0x14];
};

struct FGameServiceMatchInfo {
    BYTE                unk_0[0x4];
    INT                 unk_4;
    BYTE                unk_8[0x14];
    INT                 unk_1c;
    BYTE                unk_20[0x4];
    ANSICHAR            unk_24[0x20];
    ANSICHAR            unk_44[0x20];
    FGameServiceAddress Addresses[3];
    BYTE                unk_ac[0x1c];
    INT                 bPassword;
    BYTE                unk_cc;
    BYTE                unk_cd[0x3];
    INT                 unk_d0;
    INT                 unk_d4;
    BYTE                unk_d8[0x10];
};

// The routines of the client's base class, at RVA 0x23c900 to 0x23cde0. Each forwards to the
// object the base class holds; their names are not known.
class FGameServiceClientBase {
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
    virtual void Delete(INT bFree);

    void UnkFunc_10b3c930();
    INT UnkFunc_10b3c940(const ANSICHAR *Name, const ANSICHAR *Password, const ANSICHAR *Version, INT D);
    INT UnkFunc_10b3c950(const ANSICHAR *Name);
    INT UnkFunc_10b3c990(const ANSICHAR *Version, const ANSICHAR *Name, const ANSICHAR *Password,
                         const ANSICHAR *D, const ANSICHAR *E, const ANSICHAR *F, const ANSICHAR *G);
    void UnkFunc_10b3c9c0();
    INT UnkFunc_10b3c9e0(const ANSICHAR *Name, const ANSICHAR *B, INT C);
    INT UnkFunc_10b3c9f0(const ANSICHAR *Name);
    INT UnkFunc_10b3ca00(const ANSICHAR *Name);
    INT UnkFunc_10b3ca20(const ANSICHAR *Name);
    INT UnkFunc_10b3ca60(const ANSICHAR *Name, const void *Data, INT Size);
    void UnkFunc_10b3caa0();
    INT UnkFunc_10b3cb00(INT A, INT B);
    INT UnkFunc_10b3cb10(INT A, INT B, INT C);
    INT UnkFunc_10b3cb20(INT A, INT Lobby, INT C);
    INT UnkFunc_10b3cb50(const ANSICHAR *Name, INT Field, INT Value);
    BYTE UnkFunc_10b3cb60(INT A, INT Lobby);
    INT UnkFunc_10b3cba0(INT A, INT Lobby, INT C, INT D, INT E, INT F, INT G, const ANSICHAR *Password,
                         const void *Info, INT InfoSize, INT K, INT L);
    INT UnkFunc_10b3cbc0(INT A, INT Lobby, const ANSICHAR *Name, const ANSICHAR *D);
    INT UnkFunc_10b3cbe0(INT A, INT Lobby);
    INT UnkFunc_10b3cbf0(INT A, INT Lobby);
    INT UnkFunc_10b3cc10(INT A, INT Lobby, const ANSICHAR *Name, const ANSICHAR *D);
    INT UnkFunc_10b3cc20(INT A, INT Lobby, const ANSICHAR *Name);
    INT UnkFunc_10b3cc40(const ANSICHAR *Name);
    void UnkFunc_10b3cc70();
    INT UnkFunc_10b3cc90();
    INT UnkFunc_10b3cca0(const ANSICHAR *Game, INT B, INT C);
    INT UnkFunc_10b3ccb0(const ANSICHAR *Name, INT Count);
    INT UnkFunc_10b3cce0(const ANSICHAR **Names, INT Count);
    INT UnkFunc_10b3cd00(INT Rank, INT Count);
    INT UnkFunc_10b3cd10(const ANSICHAR *Column, INT B);
    INT UnkFunc_10b3cd20(const ANSICHAR **Columns, INT Count);
    void UnkFunc_10b3cdb0();
    INT UnkFunc_10b3cdd0(INT A, void *Items, INT Count, void *Callback, void *Context, INT *Result);

    BYTE unk_4[0x38];
    BYTE unk_3c;
    BYTE unk_3d[0x3];
};

// 0x84 bytes for each network address of this computer; what they hold is not known.
struct ubi_cdkey_socket {
    BYTE unk_0[0x84];
};

// The services the client is logged on to; FGameServiceClient::Connected.
enum {
    CONNECTED_CdKey = 0x1,
    CONNECTED_2     = 0x2,
    CONNECTED_4     = 0x4,
    CONNECTED_8     = 0x8,
    CONNECTED_10    = 0x10
};

// The ubi.com client object: 0x15a0 bytes, made by OnlineStart.
class FGameServiceClient : public FGameServiceClientBase {
public:
    BYTE                           unk_40[0x2];
    ANSICHAR                       ServerPassword[0x21];
    ANSICHAR                       GamePassword[0x11];
    ANSICHAR                       SavedPassword[0x11];
    BYTE                           unk_85[0x3];
    INT                            unk_88;
    BYTE                           unk_8c[0x42a];
    BYTE                           unk_4b6;
    BYTE                           unk_4b7;
    BYTE                           bInMatch;
    BYTE                           unk_4b9[0x7];
    INT                            unk_4c0;
    INT                            unk_4c4;
    INT                            unk_4c8;
    INT                            unk_4cc;
    TCHAR                          unk_4d0[0x10];
    INT                            unk_4f0;
    INT                            unk_4f4;
    INT                            unk_4f8;
    INT                            unk_4fc;
    INT                            unk_500;
    FGameServiceMatchList          Rooms;
    BYTE                           unk_514[0x4];
    FGameServiceMatchList          FriendRooms;
    BYTE                           unk_528[0x4];
    BYTE                           unk_52c;
    BYTE                           unk_52d;
    BYTE                           unk_52e[0xa];
    FGameServiceMatchInfo          MatchInfo;
    class UGameServiceSubsystem   *Owner;
    INT                            unk_624;
    BYTE                           Connected;     // CONNECTED_ flags
    BYTE                           unk_629[0x3];
    TArray<FGameServicePlayer>     unk_62c;
    TArray<FGameServicePlayer>     unk_638;
    BYTE                           unk_644[0x5c];
    BYTE                           unk_6a0[0x4];
    BYTE                           unk_6a4;
    BYTE                           unk_6a5;
    BYTE                           unk_6a6;
    BYTE                           unk_6a7;
    INT                            unk_6a8;
    BYTE                           unk_6ac[0x84];
    UObject                       *unk_730;
    BYTE                           unk_734[0xc8];
    TArray<FGameServiceScore>      unk_7fc;
    TArray<FGameServiceLobby>     *Lobbies;
    BYTE                           unk_80c[0x1c];
    INT                            unk_828;
    BYTE                           unk_82c[0x4];
    INT                            CurrentLobby;
    INT                            unk_834;
    INT                            unk_838;
    INT                            unk_83c;
    INT                            unk_840;
    INT                            unk_844;
    BYTE                           unk_848[0x14];
    INT                            unk_85c;
    BYTE                           unk_860[0xa0];
    ANSICHAR                       ServerAddress[0x14];
    _WORD                          ServerPort;
    BYTE                           unk_916[0x68];
    TCHAR                          UserName[0x10];
    BYTE                           unk_99e[0x2ae];
    BYTE                           unk_c4c;
    BYTE                           unk_c4d[0x3];
    FRoomPinger                    Pinger;
    BYTE                           unk_c70[0x4];
    TArray<FGameServiceFriend>     Friends;
    TArray<FGameServiceBannedName> BlackList;
    TArray<FGameServiceInvite>     Invites;
    INT                            LadderTeam;
    INT                            LadderGameMode;
    BYTE                           unk_ca0[0x4];
    INT                            unk_ca4;
    BYTE                           unk_ca8[0xc];
    INT                            unk_cb4;
    INT                            unk_cb8;
    BYTE                           unk_cbc[0x8];
    TArray<FGameServiceRequest>    Requests;
    INT                            unk_cd0;
    TCHAR                          UbiMOTD[0x201];
    TCHAR                          GameMOTD[0x201];
    BYTE                           unk_14d8[0x1c];
    _WORD                          unk_14f4;
    ANSICHAR                       unk_14f6[0x82];
    INT                            unk_1578;
    INT                            unk_157c;
    BYTE                           unk_1580[0xc];
    ubi_cdkey_socket              *unk_158c;
    INT                            unk_1590;
    INT                            unk_1594;
    INT                            unk_1598;
    INT                            unk_159c;

    // The number of the lobby the player is in.
    INT GetLobbyId()
    {
        return CurrentLobby < Lobbies->Num() ? (*Lobbies)(CurrentLobby).unk_8 : 0;
    }

    // The first number of the lobby the player is in.
    INT GetLobbyGroup()
    {
        return CurrentLobby < Lobbies->Num() ? (*Lobbies)(CurrentLobby).unk_4 : 0;
    }

    // The share of the last matches the player finished, or -1 while there are fewer than ten.
    INT GetFinishedPercent()
    {
        INT Started = unk_cb4;
        INT Finished = Started - unk_cb8;
        return Started >= 10 ? Finished * 100 / Started : -1;
    }

    void RemoveInvite(INT Index)
    {
        if (Index < Invites.Num())
            Invites.Remove(Index);
    }

    // The place in the lobby list of the lobby with these two numbers, or -1.
    INT FindLobby(INT Group, INT Id)
    {
        for (INT i = 0; i < Lobbies->Num(); i++)
            if (Group == (*Lobbies)(i).unk_4 && Id == (*Lobbies)(i).unk_8)
                return i;
        return -1;
    }

    BYTE UnkFunc_10a71df0();
    UBOOL IsLoggedOff() { return unk_1598 == 2; }
    INT GetMode() { return unk_159c; }
    UBOOL IsConnecting() { return unk_1598 == 1 || unk_1598 == 3; }
    void Tick();
    void UnkFunc_10a72ec0();
    void CreateRoomFailed();
    void UnkFunc_10a72f10();
    void UnkFunc_10a730c0(const ANSICHAR *Address, _WORD Port);
    void SetServerPassword(const ANSICHAR *Password);
    void SetGamePassword(const ANSICHAR *Password);
    void ClearGamePassword();
    void RestoreGamePassword();
    void GetSavedPassword(ANSICHAR *Password);
    void GetGamePassword(ANSICHAR *Password);
    INT GetAuthState(FString AuthIdText);
    BYTE GetPlayerGlobalId(FString PlayerName, void *GlobalId);
    void ActivateCdKey(FString Key, BYTE bRenew);
    FString GetGlobalIdText();
    void JoinMatch(INT Group, INT Lobby, INT Match, INT bAnyLobby);
    void LeaveRoom();
    BYTE QueryAddress(INT Slot, INT Lobby);
    void JoinLobbyToHost(INT Lobby);
    void JoinLobby(INT Lobby);
    INT FindLobbyEntry(INT LobbyId, INT GroupId);
    void CheckWaitingCDKeys();
    void NotifyMatchEvent(BYTE Event);
    BYTE AuthorizeCDKey(BYTE bServer);
    void AuthorizeServerCDKey();
    void UnkFunc_10a78ca0(BYTE bSet);
    void ConnectionFailed();
    void SetRoom(const FGameServiceMatch &Match);
    static void AddLog(INT Id);
    void AddLadderRequest(INT Id, TArray<FGsLadderInfo> *LadderInfos, INT Team, INT GameMode);
    void AddGroupRequest(INT Id, INT Kind, const TArray<INT> &Data);
    FString GetLobbyName(INT Index);
    FString GetUbiMOTD();
    FString GetGameMOTD();
    void ClearLobbies();
    void CloseCdKey();
    void Reset();

    void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
    FGameServiceClient(class UGameServiceSubsystem *InOwner);
};

// The object the natives reach the service through.
struct UnkType_3923C0 {
    BYTE                         unk_0[0x40];
    class UGameServiceSubsystem *unk_40;
    BYTE                         unk_44[0xec];
    class ULevel                *unk_130;
    BYTE                         unk_134[0x4];
    class ULevel                *unk_138;
};
extern UnkType_3923C0 *unk_3923c0;

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, class FOutputDevice &Ar) = 0;
};

// Core.Subsystem: 0x2c bytes, 23 virtual functions
class USubsystem : public UObject, public FExec {
public:
    virtual ~USubsystem();
    virtual void Tick(FLOAT DeltaTime);
};

// Engine.MatchmakingSubsystem: 0x30 bytes, 203 virtual functions
class UMatchmakingSubsystem : public USubsystem {
public:
    virtual ~UMatchmakingSubsystem();
    virtual FString GetLobbyName(INT Index);
    virtual void VirtualSlot24();
    virtual const TCHAR *GetServerAddress();
    virtual INT GetServerPort();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void OnlineStart();
    virtual void OnlineStop();
    virtual void Login(INT Index, INT B);
    virtual void VirtualSlot32();
    virtual void Logout(INT bSilent);
    virtual INT IsLoggedOn();
    virtual INT UsedSilentLogon();
    virtual void VirtualSlot36();
    virtual FString GetUserName(INT Index);
    virtual void VirtualSlot38();
    virtual FString GetLoggedInUserName();
    virtual void CreateAccount(INT A, const FString &Name, const FString &Password);
    virtual FString GetUbiMOTD();
    virtual FString GetGameMOTD();
    virtual void SetAccountPassword(INT Index, const FString &Password);
    virtual void RemoveAccount(INT Index);
    virtual INT AddAccount(const FString &Name, const FString &Password, INT bLogin);
    virtual void SetAccountFlag(INT Index, INT bSet);
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void LeaveLobby();
    virtual void VirtualSlot51();
    virtual INT MatchQuery(FString MapName, INT GameModes, INT LadderGame, INT LowerLevel,
                           INT UpperLevel, INT PlayerLevel, INT LobbyIndex, FString ServerName,
                           INT Private, INT unk_1, INT unk_2, INT bAnyVersion, INT bFull,
                           INT bCheckBlackList, INT Alternate, INT Tutor, INT PlayerTime);
    virtual INT MatchQueryGetNumMatch(INT LobbyIndex);
    virtual FString GetMatchMapPublicName(INT Index, INT Unused);
    virtual FString GetMatchServerName(INT Index, INT Unused);
    virtual FString GetMatchMapName(INT Index, INT Unused);
    virtual INT MatchQueryGetGameMode(INT A, INT B);
    virtual INT MatchQueryGetMapAmateur(INT A, INT B);
    virtual INT MatchQueryIsLadderGame(INT A, INT B);
    virtual INT MatchQueryGetGameLevel(INT A, INT B);
    virtual void VirtualSlot61();
    virtual INT MatchQueryGetGameState(INT A, INT B);
    virtual INT MatchQueryGetTimeRemaining(INT A, INT B);
    virtual INT MatchQueryIsSpyAvailable(INT A, INT B);
    virtual INT MatchQueryIsSentryAvailable(INT A, INT B);
    virtual INT MatchQueryGetNumSlotsUsed(INT A, INT B);
    virtual INT MatchQueryGetNumSlotsFree(INT A, INT B);
    virtual INT MatchQueryGetPrivateSlotsFree(INT A, INT B);
    virtual INT MatchQueryGetPublicSlotsFree(INT A, INT B);
    virtual INT MatchQueryGetPrivateSlotsUsed(INT A, INT B);
    virtual INT MatchQueryGetPublicSlotsUsed(INT A, INT B);
    virtual INT MatchQueryGetMaxPlayers(INT A, INT B);
    virtual INT MatchQueryGetNbrPlayers(INT A, INT B);
    virtual INT MatchQueryGetbGamesInARowPlaying(INT A, INT B);
    virtual INT MatchQueryIsPunkBusterEnabled(INT A, INT B);
    virtual INT MatchQueryIsLocked(INT A, INT B);
    virtual FString MatchQueryGetCompatibilityVersion(INT Index);
    virtual FString GetCurrentVersion();
    virtual void MatchQueryJoinMatch(INT A, INT B, FString C, FString D);
    virtual void RequestMatchInfo(const FString &Address, INT Port, INT C);
    virtual void JoinMatchWithIp(INT A, FString B, FString C);
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void LeaveMatch();
    virtual void CreateMatch(INT A, FString B, FString C, INT D);
    virtual void MatchConnected();
    virtual void StartMatch(class AGameReplicationInfo *GRI);
    virtual void MatchFinished(class AGameReplicationInfo *GRI);
    virtual void NotifyPlayerDisconnection(class APlayerReplicationInfo *PRI);
    virtual INT GetResultsCount();
    virtual FString GetResultPlayerName(INT Index);
    virtual INT GetResultTeamInfo(INT Index, INT &PrevScore, INT &Score, INT &PrevLevel, INT &Level);
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void MatchSetServerName(FString Value);
    virtual void MatchSetServerPassword(FString Value);
    virtual void VirtualSlot97();
    virtual void MatchSetMapName(FString Value);
    virtual void MatchSetMapPublicName(FString Value);
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual INT MatchQueryIsTutoratMode(INT A, INT B);
    virtual void VirtualSlot119();
    virtual INT MatchQueryIsAlternateMode(INT A, INT B);
    virtual void VirtualSlot121();
    virtual INT MatchQueryIsDedicatedServerMode(INT A, INT B);
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual FString BlackListGetName(INT Index);
    virtual void BLIgnorePlayer(FString Value);
    virtual void BLUnIgnorePlayer(FString Value);
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void AskUBICOMWhichRoomHeIs(const FString &FriendName);
    virtual void GetGroupInfo(INT Index);
    virtual INT GetFriendLobbyIndex();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual UBOOL IsFriendAlreadyInRoom(INT Index);
    virtual void SendInvitationToAFriend(INT Index);
    virtual INT GetInvitationLobbyIndex(INT InvitationIndex);
    virtual void VirtualSlot143();
    virtual void CurrentInvitationDelete();
    virtual FString GetFriendSearchedName();
    virtual void VirtualSlot146();
    virtual void AddFriend(const FString &PlayerName);
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void AnswerGameInvite(INT A, INT B, INT C, FString D);
    virtual void VirtualSlot153();
    virtual void RemoveRedundantInvitation(INT Index);
    virtual FString GetInvitePassword(INT Index);
    virtual void VirtualSlot156();
    virtual void RemoveFriend(FString Name);
    virtual void VirtualSlot158(INT Index);
    virtual FString GetFriendName(INT Index);
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual FString GetFriendGameTitle(INT Index);
    virtual void VirtualSlot169();
    virtual void PlayerKickOut(const TCHAR *Name);
    virtual void PlayerKickBan(const TCHAR *Name);
    virtual void VirtualSlot172();
    virtual FString GetInviteSenderName(INT Index);
    virtual void VirtualSlot174();
    virtual FString RecentPlayerGetName(INT Index);
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void RequestAvailableContent();
    virtual void DownloadContent(FString Value);
    virtual INT LadderDyn_GetPlayerScore(INT A, INT B);
    virtual INT LadderDyn_GetPlayerLevel(INT A, INT B);
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void LadderSta_GetPlayersInfo(TArray<FGsLadderInfo> &LadderInfos);
    virtual void LadderSta_GetNumBlockInfo(TArray<FGsLadderInfo> &LadderInfos, INT Rank, INT NbPlayers);
    virtual void LadderSta_GetPlayerBlockInfo(TArray<FGsLadderInfo> &LadderInfos, const TCHAR *Name, INT NbPlayers);
    virtual void VirtualSlot188();
    virtual BYTE LoadCdKeyInfo();
    virtual void ActivateCdKey(FString Value);
    virtual FString GetCdKeyGlobalId();
    virtual void AuthorizeServerCdKey();
    virtual INT GetAuthState(FString AuthIdText);
    virtual BYTE GetPlayerGlobalId(FString PlayerName, void *GlobalId);
    virtual void VirtualSlot195();
    virtual void LockMatch();
    virtual void UnlockMatch();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200();
    virtual void VirtualSlot201();
    virtual void VirtualSlot202();

    UObject *Listener;    // cleared by the ListenerDestroyed native
};

// GameService.GameServiceSubsystem: 0xa0 bytes
class UGameServiceSubsystem : public UMatchmakingSubsystem {
public:
    UGameServiceSubsystem();
    virtual ~UGameServiceSubsystem();
    virtual UBOOL Exec(const TCHAR *Cmd, class FOutputDevice &Ar);
    virtual void Serialize(FArchive &Ar);
    virtual void Tick(FLOAT DeltaTime);
    virtual FString GetLobbyName(INT Index);
    virtual const TCHAR *GetServerAddress();
    virtual INT GetServerPort();
    virtual void OnlineStart();
    virtual void OnlineStop();
    virtual void Login(INT Index, INT B);
    virtual void Logout(INT bSilent);
    virtual FString GetUserName(INT Index);
    virtual FString GetLoggedInUserName();
    virtual void CreateAccount(INT A, const FString &Name, const FString &Password);
    virtual FString GetUbiMOTD();
    virtual FString GetGameMOTD();
    virtual void SetAccountPassword(INT Index, const FString &Password);
    virtual void RemoveAccount(INT Index);
    virtual INT AddAccount(const FString &Name, const FString &Password, INT bLogin);
    virtual void SetAccountFlag(INT Index, INT bSet);
    virtual void LeaveLobby();
    virtual INT MatchQuery(FString MapName, INT GameModes, INT LadderGame, INT LowerLevel,
                           INT UpperLevel, INT PlayerLevel, INT LobbyIndex, FString ServerName,
                           INT Private, INT unk_1, INT unk_2, INT bAnyVersion, INT bFull,
                           INT bCheckBlackList, INT Alternate, INT Tutor, INT PlayerTime);
    virtual FString GetMatchMapPublicName(INT Index, INT Unused);
    virtual FString GetMatchServerName(INT Index, INT Unused);
    virtual FString GetMatchMapName(INT Index, INT Unused);
    virtual FString MatchQueryGetCompatibilityVersion(INT Index);
    virtual FString GetCurrentVersion();
    virtual void MatchQueryJoinMatch(INT A, INT B, FString C, FString D);
    virtual void RequestMatchInfo(const FString &Address, INT Port, INT C);
    virtual void JoinMatchWithIp(INT A, FString B, FString C);
    virtual void LeaveMatch();
    virtual void CreateMatch(INT A, FString B, FString C, INT D);
    virtual void MatchConnected();
    virtual void StartMatch(class AGameReplicationInfo *GRI);
    virtual void MatchFinished(class AGameReplicationInfo *GRI);
    virtual void NotifyPlayerDisconnection(class APlayerReplicationInfo *PRI);
    virtual INT GetResultsCount();
    virtual FString GetResultPlayerName(INT Index);
    virtual INT GetResultTeamInfo(INT Index, INT &PrevScore, INT &Score, INT &PrevLevel, INT &Level);
    virtual void VirtualSlot94();
    virtual void MatchSetMapName(FString Value);
    virtual void MatchSetMapPublicName(FString Value);
    virtual FString BlackListGetName(INT Index);
    virtual void BLIgnorePlayer(FString Value);
    virtual void BLUnIgnorePlayer(FString Value);
    virtual void AskUBICOMWhichRoomHeIs(const FString &FriendName);
    virtual void GetGroupInfo(INT Index);
    virtual INT GetFriendLobbyIndex();
    virtual UBOOL IsFriendAlreadyInRoom(INT Index);
    virtual void SendInvitationToAFriend(INT Index);
    virtual INT GetInvitationLobbyIndex(INT InvitationIndex);
    virtual void CurrentInvitationDelete();
    virtual FString GetFriendSearchedName();
    virtual void AddFriend(const FString &PlayerName);
    virtual void VirtualSlot148();
    virtual void RemoveRedundantInvitation(INT Index);
    virtual FString GetInvitePassword(INT Index);
    virtual void RemoveFriend(FString Name);
    virtual void VirtualSlot158(INT Index);
    virtual FString GetFriendName(INT Index);
    virtual FString GetFriendGameTitle(INT Index);
    virtual void PlayerKickOut(const TCHAR *Name);
    virtual void PlayerKickBan(const TCHAR *Name);
    virtual FString GetInviteSenderName(INT Index);
    virtual FString RecentPlayerGetName(INT Index);
    virtual void LadderSta_GetPlayersInfo(TArray<FGsLadderInfo> &LadderInfos);
    virtual void LadderSta_GetNumBlockInfo(TArray<FGsLadderInfo> &LadderInfos, INT Rank, INT NbPlayers);
    virtual void LadderSta_GetPlayerBlockInfo(TArray<FGsLadderInfo> &LadderInfos, const TCHAR *Name, INT NbPlayers);
    virtual void ActivateCdKey(FString Value);
    virtual FString GetCdKeyGlobalId();
    virtual void AuthorizeServerCdKey();
    virtual INT GetAuthState(FString AuthIdText);
    virtual BYTE GetPlayerGlobalId(FString PlayerName, void *GlobalId);
    virtual void LockMatch();
    virtual void UnlockMatch();

    void NotifyLogonEvent(INT Event);
    void NotifyMatchEvent(BYTE Event);
    void NotifyFriendEvent(BYTE Event);
    void NotifyStatEvent(BYTE Event);
    void NotifyOnLineEvent(BYTE Event);
    void NotifyCDKeyEvent(BYTE Event);
    void NotifyKickAck(BYTE bBan, const ANSICHAR *Name);
    void QueryLadderColumns(INT Team);
    UBOOL IsResultsTimeOver();
    void SendMatchStats(const ANSICHAR *Name);
    void AddResult(APlayerReplicationInfo *PRI, BYTE bLeft);
    void SetPlayerGadgets(APlayerReplicationInfo *PRI);
    void SendLadderStats();
    void SetLadderColumns(INT Team);
    void SendMatchResults();
    void RequestLadderScores();
    INT GetLevelBracket(INT Level);
    INT SendResults(BYTE bAborted);
    INT SendGroup(const INT *Values, INT Count, INT Kind);
    void SendSession();
    void SendObjectives();
    void SendEmptyGroup();
    INT GetSpyGadgets();
    INT GetMercGadgets();
    void AddObjectiveStats(ASObjective *Objective, TArray<INT> *Data);

    FGameServiceClient          *Client;
    TArray<FGameServiceAccount>  Accounts;
    INT                          CurrentAccount;
    volatile INT                 unk_44;    // the connection thread sets it
    TArray<FGameServiceMatch>    Matches;
    INT                          unk_54;
    FString                      unk_58;
    FString                      unk_64;
    FString                      unk_70;
    TArray<FGameServiceResult>   Results;
    AGameReplicationInfo        *GameInfo;
    INT                          PlayerCount;
    FLOAT                        ResultsTimeout;
    INT                          unk_94;
    INT                          unk_98;
    BYTE                         unk_9c;
    BYTE                         unk_9d;
};

#endif // VERSUS_GAMESERVICE_H
