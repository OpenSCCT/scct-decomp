// versus_level_received_text.h -- what a level needs to answer the control lines of a connection
//
// Offsets come from the retail code at 0xf78e0-0xf823b. Class names are the engine's
// registrations; script members and events carry the names of the script packages. Members with
// another source are marked where they stand.
#ifndef VERSUS_LEVEL_RECEIVED_TEXT_H
#define VERSUS_LEVEL_RECEIVED_TEXT_H

#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned int UINT;

extern "C" {
__declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Src, UINT Count);
}

DWORD appCycles();
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X < High ? X : High;
}

class UObject;
class UFunction;
class UPlayer;
class UNetDriver;
class UNetConnection;
class ULevel;

// Names by their index in the global name table.
enum EName { NAME_None = 0, NAME_PreLogin = 0xcfc, NAME_TravelError = 0x1411 };

class FName {
public:
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
};

class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    void Remove(INT Index, INT Count = 1);
};

// A loop over the items of an array. The compiled code shows the object: the array's address is
// read once, the item's address is worked out from the index on every pass. Names are ours.
template <class T> class TArrayIterator {
public:
    TArrayIterator(TArray<T> &InArray) : Array(InArray), Index(0) {}
    bool IsValid() const { return Index < Array.Num(); }
    void Next() { Index++; }
    T *operator->() const { return &Array(Index); }

private:
    TArray<T> &Array;
    INT        Index;
};

// A dynamic string: an array of TCHAR that includes the terminating zero.
class FString : public FArray {
public:
    FString() {}
    FString(const FString &Other);
    FString(const TCHAR *Text);
    FString(const ANSICHAR *Text);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Text);
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }
};

struct FGuid {
    DWORD A, B, C, D;

    FGuid() {}
    FGuid(DWORD InA, DWORD InB, DWORD InC, DWORD InD) : A(InA), B(InB), C(InC), D(InD) {}
};

UBOOL GuidsEqual(const FGuid &First, const FGuid &Second);      // name recorded with 0xf8810

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FGuid &Guid);

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual void Flush();
    void __cdecl Logf(const TCHAR *Format, ...);
};

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Command, FOutputDevice &Ar);
};

// The root of the object classes: 0x28 bytes, 22 virtual functions.
class UObject {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);  // +0x10
    virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07();
    virtual void VirtualSlot08(); virtual void VirtualSlot09(); virtual void VirtualSlot10();
    virtual void VirtualSlot11(); virtual void VirtualSlot12(); virtual void VirtualSlot13();
    virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20(); virtual void VirtualSlot21();

    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
    FName GetFName() const { return Name; }
    UObject *GetOuter() const { return Outer; }

    BYTE     unk_4[0x18 - 0x4];
    UObject *Outer;                 // +0x18
    DWORD    ObjectFlags;           // +0x1c
    FName    Name;                  // +0x20
    UObject *Class;                 // +0x24
};

// Told when the player is taken elsewhere.
class UTravelNotify : public UObject {
public:
    void eventTravelError(BYTE Reason)
    {
        struct { BYTE Reason; } Parms;
        Parms.Reason = Reason;
        ProcessEvent(FindFunctionChecked(NAME_TravelError), &Parms);
    }
};
extern UTravelNotify *GTravelNotifyObject;

enum { TRAVELNOTICE_InvalidCDKey = 11 };        // name invented

// Asks another host to be let in; answers players who ask this host.
class FTravelLauncher {
public:
    bool ReceivedText(UNetConnection *From, const TCHAR *Text);
};
extern FTravelLauncher *GTravelLauncher;        // 0x10c8bbf4

class FTravelListener {
public:
    bool ReceivedText(const TCHAR *ServerURL, UNetConnection *From, const TCHAR *Text);
};
extern FTravelListener *GTravelListener;        // 0x10c8bbf0

extern UBOOL GConnectionAsServerOnly;           // the host itself does not play
extern INT _lan_mode;

// One package both ends agreed on: 0x44 bytes.
struct FPackageInfo {
    FString  URL;
    UObject *Linker;                // +0x0c
    UObject *Parent;
    FGuid    Guid;                  // +0x14
    BYTE     unk_24[0x38 - 0x24];
    INT      LocalGeneration;       // +0x38
    INT      RemoteGeneration;      // +0x3c
    DWORD    PackageFlags;

    ~FPackageInfo();
};

class UPackageMap : public UObject {
public:
    // FAKEMATCH: the original is an ordinary member (0x5a260), which the link passes `this` on the
    // stack.
    void Copy(const UPackageMap &Other);

    TArray<FPackageInfo> List;      // +0x28
};

// A game address: protocol, host, port, map and options.
enum ETravelType { TRAVEL_Absolute, TRAVEL_Partial, TRAVEL_Relative };

struct FURL {
    FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type);
    ~FURL();

    FString Protocol;
    FString Host;                   // +0x0c
    INT     Port;
    FString Map;                    // +0x1c
    TArray<FString> Op;             // +0x28
    FString Portal;
    INT     Valid;                  // +0x40
};

class AActor : public UObject {
public:
    BYTE unk_28[0x2dd - 0x28];
    BYTE RemoteRole;                // +0x2dd
    BYTE Role;                      // +0x2de
    BYTE unk_2df;
};

class APlayerController : public AActor {
public:
    static UObject PrivateStaticClass;

    void eventInitInputSystem();
    void eventTravelPostAccept();

    BYTE     unk_2e0[0x2fc - 0x2e0];
    AActor  *Pawn;                  // +0x2fc
    BYTE     unk_300[0x4a4 - 0x300];
    UPlayer *Player;                // +0x4a4
    BYTE     unk_4a8[0x4f0 - 0x4a8];
    DWORD    ShowFlags;             // +0x4f0
    BYTE     unk_4f4[0x4fc - 0x4f4];
    INT      RendMap;               // +0x4fc
};

class AGameInfo : public AActor {
public:
    void eventPreLogin(const FString &Options, const FString &Address, FString &Error);
    APlayerController *eventLogin(const FString &Portal, const FString &Options, FString &Error);
    void eventPostLogin(APlayerController *NewPlayer);

    BYTE     unk_2e0[0x2f8 - 0x2e0];
    BITFIELD bRestartLevel : 1;     // +0x2f8
    BITFIELD bPauseable : 1;
    BITFIELD bWeaponStay : 1;
    BITFIELD bCanChangeSkin : 1;
    BITFIELD bTeamGame : 1;
    BITFIELD bGameEnded : 1;
    BITFIELD bOverTime : 1;
    BITFIELD bAlternateMode : 1;
    BITFIELD bCanViewOthers : 1;
    BITFIELD bDelayedStart : 1;
    BITFIELD bWaitingToStartMatch : 1;
    BITFIELD bChangeLevels : 1;
    BITFIELD bAlreadyChanged : 1;
    BITFIELD bLoggingGame : 1;
    BITFIELD bEnableStatLogging : 1;
};

class ALevelInfo : public AActor {
public:
    BYTE       unk_2e0[0x434 - 0x2e0];
    BITFIELD   bLonePlayer : 1;     // +0x434
    BYTE       unk_438[0x4dc - 0x438];
    AGameInfo *Game;                // +0x4dc
};

// Engine.Player: 0x68 bytes.
class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    APlayerController *Actor;       // +0x30
    BYTE               unk_34[0x44 - 0x34];
    INT                CurrentNetSpeed;     // +0x44
    BYTE               unk_48[0x68 - 0x48];
};

enum EConnectionState { USOCK_Invalid, USOCK_Closed, USOCK_Pending, USOCK_Open };

class UNetConnection : public UPlayer {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual FString LowLevelGetRemoteAddress();     // +0x60
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void FlushNet();        // +0x70

    void SendPackageMap();          // name invented, RVA 0x10d0b0

    UNetDriver      *Driver;        // +0x68
    EConnectionState State;
    FURL             URL;           // +0x70
    UPackageMap     *PackageMap;    // +0xb4
    BYTE             unk_b8[0xcc - 0xb8];
    INT              Challenge;     // +0xcc, name from the text it is sent with
    INT              NegotiatedVer; // +0xd0
    INT              UserFlags;     // +0xd4, name from the text it arrives with
    FString          RequestURL;    // +0xd8
    BYTE             unk_e4[0xee8 - 0xe4];
    INT              ClosedReason;  // +0xee8, name from the text it arrives with
    UBOOL            unk_eec;       // +0xeec
    BYTE             unk_ef0[0x47b0 - 0xef0];
    UBOOL            bJoined;       // +0x47b0, name inferred
    INT              GameStates;    // +0x47b4, name inferred
    INT              CriticalObjects;       // +0x47b8, name from the text it arrives with
};

class UNetDriver : public UObject {
public:
    BYTE                     unk_28[0x4];
    TArray<UNetConnection *> ClientConnections;     // +0x2c
    UNetConnection          *ServerConnection;      // +0x38
    BYTE                     unk_3c[0x40 - 0x3c];
    UPackageMap             *MasterMap;             // +0x40
    BYTE                     unk_44[0x64 - 0x44];
    INT                      MaxClientRate;         // +0x64, role inferred
    BYTE                     unk_68[0x100 - 0x68];
    INT                      LanClients;            // +0x100, name inferred
};

class UViewport : public UPlayer {
};

class UClient : public UObject {
public:
    BYTE                unk_28[0x4];
    TArray<UViewport *> Viewports;      // +0x2c
};

class UEngine : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30();
    virtual void VirtualSlot31(); virtual void VirtualSlot32(); virtual void VirtualSlot33();
    virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void SetClientTravel(UPlayer *Player, const TCHAR *NextURL, UBOOL bItems,
                                 ETravelType TravelType);   // +0x98
    virtual INT ChallengeResponse(INT Challenge);           // +0x9c, name from its use

    BYTE     unk_28[0x8];
    UClient *Client;                // +0x30
};

// Who hears about new connections: the second base of a level.
class FNetworkNotify {
public:
    virtual INT NotifyAcceptingConnection() = 0;
    virtual void NotifyAcceptedConnection(UNetConnection *Connection) = 0;
    virtual UBOOL NotifyAcceptingChannel(void *Channel) = 0;
    virtual ULevel *NotifyGetLevel() = 0;
    virtual void NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text) = 0;
};

enum ENetRole {
    ROLE_None, ROLE_DumbProxy, ROLE_SimulatedProxy, ROLE_AutonomousProxy, ROLE_Authority
};

class ULevel : public UObject, public FNetworkNotify {
public:
    ULevel();
    virtual INT NotifyAcceptingConnection();
    virtual void NotifyAcceptedConnection(UNetConnection *Connection);
    virtual UBOOL NotifyAcceptingChannel(void *Channel);
    virtual ULevel *NotifyGetLevel();
    virtual void NotifyReceivedText(UNetConnection *Connection, const TCHAR *Text);

    void WelcomePlayer(UNetConnection *Connection, const TCHAR *Optional = L"");
    APlayerController *SpawnPlayActor(UPlayer *Player, ENetRole RemoteRole, const FURL &URL,
                                      FString &Error);
    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }

    TArray<AActor *> Actors;        // +0x2c
    BYTE             unk_38[0xec - 0x38];
    UNetDriver      *NetDriver;     // +0xec
    UEngine         *Engine;        // +0xf0
    FURL             URL;           // +0xf4
};

#endif
