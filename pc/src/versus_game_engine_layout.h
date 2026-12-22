// versus_game_engine_layout.h -- the game engine and what it drives: client, viewports, levels
//
// Class names come from the class registrations. Members without a script name are ours. Offsets
// come from the retail functions between 0xe8fa0 and 0xef152 (Versus file offsets).
#ifndef VERSUS_GAME_ENGINE_LAYOUT_H
#define VERSUS_GAME_ENGINE_LAYOUT_H

#include "versus_core_objects.h"

typedef unsigned __int64 QWORD;
typedef unsigned int BITFIELD;

double __cdecl appSeconds();

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
};

class UPlayer;
class UViewport;
class ULevel;
class UEngine;
class UGameEngine;

enum ENetRole { ROLE_None, ROLE_DumbProxy, ROLE_SimulatedProxy, ROLE_AutonomousProxy,
                ROLE_Authority };
enum ETravelType { TRAVEL_Absolute, TRAVEL_Partial, TRAVEL_Relative };

struct FTravelPair {
    INT     HashNext;
    FString Key;
    FString Value;
};

// FAKEMATCH: the original is TArray<TMap<FString, FString>::TPair>, whose assignment is at 0x150f0.
class FTravelPairs : public TArray<FTravelPair> {
public:
    FTravelPairs &operator=(const FTravelPairs &Other);
};

// What players carry along, by player name.
// FAKEMATCH: the original is TMap<FString, FString>, constructor at 0x14200, destructor at 0xab0d0.
class FTravelInfo {
public:
    FTravelPairs Pairs;             // +0x00
    INT         *Hash;              // +0x0c
    INT          HashCount;         // +0x10

    FTravelInfo();
    ~FTravelInfo();
    void Rehash();
    FTravelInfo &operator=(const FTravelInfo &Other);
    FString &Set(const TCHAR *Key, const TCHAR *Value);
};

// The address of a level: protocol://host:port/map?option#portal
// TArray<FString>, whose copies copy the strings.
class FStringArray : public TArray<FString> {
public:
    FStringArray() {}
    FStringArray(const FStringArray &Other);
    ~FStringArray() {}
    FStringArray &operator=(const FStringArray &Other);
    void Empty(INT Slack = 0);
};

struct FURL {
    FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type);
    ~FURL();

    FString         Protocol;       // +0x00
    FString         Host;           // +0x0c
    INT             Port;           // +0x18
    FString         Map;            // +0x1c
    FStringArray    Op;             // +0x28
    FString         Portal;         // +0x34
    INT             Valid;          // +0x40

    UBOOL HasOption(const TCHAR *Test) const;
    const TCHAR *GetOption(const TCHAR *Match, const TCHAR *Default) const;
    UBOOL IsInternal() const;
    UBOOL IsLocalInternal() const;
    // The link passes `this` on the stack.
    FString __stdcall String(UBOOL bFullyQualified = 0) const;
};

// A console command handler: the second base of the engine and the audio subsystem.
class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Command, FOutputDevice &Ar);
};

extern FOutputDevice *GLog;
extern UObject *GObjTransientPkg;
inline UObject *GetTransientPackage() { return GObjTransientPkg; }

// Hands an address to the web browser.
void appLaunchURL(const TCHAR *URL, const TCHAR *Parms, FString *Error);

// Writes the objects of a package that Base reaches to a file; RVA 0x1baa0.
UBOOL __cdecl SavePackage(UObject *InOuter, UObject *Base, DWORD TopLevelFlags,
                          const TCHAR *Filename, FOutputDevice *Error, ULinkerLoad *Conform);
extern UBOOL GIsClient;

// The device that shows slow work; only the slots the engine calls are named.
class FFeedbackContext {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual void BeginSlowTask(const TCHAR *Task, UBOOL bStatusWindow);     // +0x0c
    virtual void EndSlowTask();                                             // +0x10
};

// The warning device is one.
inline FFeedbackContext *SlowTasks() { return (FFeedbackContext *)GWarn; }

class FFileManager {
public:
    virtual void VirtualSlot00(); virtual void VirtualSlot01(); virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual INT FileSize(const TCHAR *Filename);                            // +0x10
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL bRequireExists = 0,
                         UBOOL bEvenReadOnly = 0);                          // +0x14
    virtual UBOOL Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL bReplace = 1,
                       UBOOL bEvenReadOnly = 0, UBOOL bAttributes = 0, UBOOL unk_5 = 0,
                       UBOOL unk_6 = 0);                                    // +0x18
    virtual void VirtualSlot07(); virtual void VirtualSlot08(); virtual void VirtualSlot09();
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL bTree = 0);        // +0x28
};

extern FFileManager *GFileManager;

// Machine facts; only the folder that saved games go to is used here.
struct FPlatformInfo_46cc {
    BYTE    unk_0[0x34];
    FString SavePath;               // +0x34, name inferred from its use
};

extern FPlatformInfo_46cc *GPlatformInfo;

class FMemCache {
public:
    void Flush(QWORD Id = 0, DWORD Mask = ~0, UBOOL bIgnoreLocked = 0);
    void Tick();
};

extern FMemCache GCache;

// The class of an actor, as far as cleaning up calls it.
class UActorClass : public UClass {
public:
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30();
    virtual void CleanupDestroyed(BYTE *Data);      // +0x7c
};

class AActor : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE              unk_28[0x1a0 - 0x28];
    class ALevelInfo *Level;        // +0x1a0
    class ULevel     *XLevel;       // +0x1a4
    BYTE              unk_1a8[0x1d4 - 0x1a8];
    UObject          *unk_1d4;      // +0x1d4: deleted along with the actor
    BYTE              unk_1d8[0x1f4 - 0x1d8];
    AActor           *Deleted;      // +0x1f4: the next destroyed actor
    BYTE              unk_1f8[0x2f0 - 0x1f8];
    BITFIELD unk_2f0_0 : 2;
    BITFIELD unk_2f0_2 : 1;
    BITFIELD unk_2f0_3 : 29;

    UActorClass *GetActorClass() const { return (UActorClass *)Class; }
};

class AMover : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE    unk_2f4[0x3a0 - 0x2f4];
    FVector SavedPos;               // +0x3a0
};

class ALevelInfo : public AActor {
public:
    BYTE  unk_2f4[0x3b0 - 0x2f4];
    FLOAT TimeSeconds;              // +0x3b0
    BYTE  unk_3b4[0x434 - 0x3b4];
    BITFIELD bLonePlayer : 1;       // +0x434
    BITFIELD bBegunPlay : 1;
    BITFIELD bPlayersOnly : 1;
    BITFIELD bDropDetail : 1;
    BITFIELD bAggressiveLOD : 1;
    BYTE  unk_438[0x49c - 0x438];
    INT   HubStackLevel;            // +0x49c
    BYTE  LevelAction;              // +0x4a0
    BYTE  unk_4a1[0x4a8 - 0x4a1];
    BYTE  NetMode;                  // +0x4a8
    BYTE  unk_4a9[0x518 - 0x4a9];
    FString NextURL;                // +0x518
    BITFIELD bNextItems : 1;        // +0x524
    FLOAT NextSwitchCountdown;      // +0x528
    INT   waitedClients;            // +0x52c
};

enum ENetMode { NM_Standalone, NM_DedicatedServer, NM_ListenServer, NM_Client };

enum { LEVACT_None, LEVACT_Loading, LEVACT_Saving, LEVACT_Connecting };

class APlayerReplicationInfo : public AActor {
public:
    BYTE    unk_2f4[0x310 - 0x2f4];
    FString PlayerName;             // +0x310
};

class AGameReplicationInfo : public AActor {
public:
    BYTE     unk_2f4[0x310 - 0x2f4];
    BITFIELD bTeamGame : 1;         // +0x310
    BITFIELD bStopCountDown : 1;
    BITFIELD bMatchHasBegun : 1;
    BITFIELD bMatchLaunching : 1;
    BITFIELD bMatchLaunchingNow : 1;
    BITFIELD bTeamSymbolsUpdated : 1;
    BITFIELD ServerOnly : 1;
};

class APlayerController : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE                    unk_2f4[0x2fc - 0x2f4];
    AActor                 *Pawn;                   // +0x2fc
    BYTE                    unk_300[0x388 - 0x300];
    APlayerReplicationInfo *PlayerReplicationInfo;  // +0x388
    BYTE                    unk_38c[0x4a4 - 0x38c];
    UPlayer                *Player;                 // +0x4a4
    BYTE                    unk_4a8[0x598 - 0x4a8];
    AGameReplicationInfo   *GameReplicationInfo;    // +0x598
};

// Engine.Player: the owner of a player controller, a viewport or a connection.
class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    APlayerController *Actor;       // +0x30
};

class UNetDriver;
class FNetworkNotify;               // who hears about new connections

class UChannel : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void Close();           // +0x60
};

class UNetConnection : public UPlayer {
public:
    BYTE        unk_34[0x44 - 0x34];
    INT         CurrentNetSpeed;    // +0x44, role inferred
    BYTE        unk_48[0x68 - 0x48];
    UNetDriver *Driver;             // +0x68
    BYTE        unk_6c[0x1d0 - 0x6c];
    FLOAT       RoundTrip;          // +0x1d0, role inferred
    INT         unk_1d4;            // +0x1d4
    INT         unk_1d8;            // +0x1d8
    BYTE        unk_1dc[0x210 - 0x1dc];
    INT         unk_210;            // +0x210

    void UpdateNetSpeed();          // name invented, RVA 0x10eac0
};

// How the rate of a connection follows its round trips: it climbs by Step while they stay below
// GoodTrip, falls from the maximum to the minimum up to BadTrip. Names invented.
struct FNetSpeedLimits {
    INT   Step;
    INT   MinRate;
    INT   MaxRate;
    INT   LanMinRate;
    INT   LanMaxRate;
    FLOAT GoodTrip;
    FLOAT BadTrip;
};

class UNetDriver : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual UBOOL InitConnect(FNetworkNotify *InNotify, FURL &URL, FString &Error);     // +0x64
    virtual UBOOL InitListen(FNetworkNotify *InNotify, FURL &URL, FString &Error);      // +0x68
    virtual void VirtualSlot27();
    virtual void TickDispatch(FLOAT DeltaTime);     // +0x70
    virtual void NotifyActorDestroyed(AActor *Actor);   // +0x74, name inferred

    BYTE                     unk_28[0x4];
    TArray<UNetConnection *> ClientConnections;     // +0x2c
    UNetConnection          *ServerConnection;      // +0x38
    FNetworkNotify          *Notify;                // +0x3c
    BYTE                     unk_40[0x4c - 0x40];
    FLOAT                    ConnectionTimeout;     // +0x4c, role inferred
    FLOAT                    InitialConnectTimeout; // +0x50, role inferred
    BYTE                     unk_54[0x90 - 0x54];
    INT                      MaxClientRate;         // +0x90, role inferred
    INT                      unk_94;                // +0x94
    FNetSpeedLimits          ClientLimits;          // +0x98
    FNetSpeedLimits          ListenLimits;          // +0xb4
    FNetSpeedLimits          DedicatedLimits;       // +0xd0
    BYTE                     unk_ec[0x4];
    double                   PingResetTime;         // +0xf0, name invented
    BYTE                     unk_f8[0x4];
    UBOOL                    bLan;                  // +0xfc, name inferred

    void ResetConnectionPing();
};

enum ELevelTick { LEVELTICK_TimeOnly, LEVELTICK_ViewportsOnly, LEVELTICK_All };

class ULevelBase : public UObject, public FExec {
public:
    TArray<AActor *> Actors;        // +0x2c
    BYTE             unk_38[0xec - 0x38];
    UNetDriver      *NetDriver;     // +0xec
    UEngine         *Engine;        // +0xf0
    FURL             URL;           // +0xf4

    ULevelBase(UEngine *InEngine, const FURL &InURL);
};

class ULevel : public ULevelBase {
public:
    BYTE        unk_138[0x198 - 0x138];
    FTravelInfo TravelInfo;         // +0x198
    BYTE        unk_1ac[0x3a4c - 0x1ac];
    AActor     *FirstDeleted;       // +0x3a4c

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
    ULevel();
    // FAKEMATCH: the original is an ordinary member at RVA 0x130cc0, which the link passes `this`
    // on the stack.
    void __stdcall Tick(ELevelTick TickType, FLOAT DeltaSeconds);
    UBOOL IsPaused();
    void CompactLists();            // name invented, RVA 0x11aa80
    void CleanupDestroyed(UBOOL bForce);
    APlayerController *SpawnPlayActor(UPlayer *Player, ENetRole RemoteRole, const FURL &URL,
                                      FString &Error);
};

class UCanvas;

class UViewport : public UPlayer {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30();
    virtual void VirtualSlot31(); virtual void VirtualSlot32(); virtual void VirtualSlot33();
    virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual UBOOL IsFullscreen();                   // +0x98, name inferred
    virtual void VirtualSlot39(); virtual void VirtualSlot40(); virtual void VirtualSlot41();
    virtual void VirtualSlot42(); virtual void VirtualSlot43(); virtual void VirtualSlot44();
    virtual void VirtualSlot45(); virtual void VirtualSlot46();
    // Name inferred: takes the mouse from the desktop or gives it back.
    virtual void SetMouseCapture(UBOOL unk_1, UBOOL unk_2, UBOOL unk_3);    // +0xbc

    BYTE        unk_34[0x38 - 0x34];
    BITFIELD    unk_38_0 : 1;       // +0x38
    BITFIELD    bShowMouse : 1;     // name inferred
    BYTE        unk_3c[0x64 - 0x3c];
    UObject    *Controller;         // +0x64: the menu controller of the viewport
    UCanvas    *Canvas;             // +0x68, type inferred
    BYTE        unk_6c[0x114 - 0x6c];
    INT         unk_114;            // +0x114
    BYTE        unk_118[0x11c - 0x118];
    ETravelType TravelType;         // +0x11c
    FString     TravelURL;          // +0x120
    UBOOL       bTravelItems;       // +0x12c
};

class UInteractionMaster : public UObject {
public:
    void MasterProcessTick(FLOAT DeltaTime);
};

class UClient : public UObject, public FExec {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void Tick();                // +0x70

    TArray<UViewport *> Viewports;      // +0x2c
    BYTE                unk_38[0x64 - 0x38];
    FLOAT               MinDesiredFrameRate;    // +0x64, role inferred
    BYTE                unk_68[0xa4 - 0x68];
    UInteractionMaster *InteractionMaster;      // +0xa4
};

// Engine.AudioSubsystem: 49 virtual functions, then its viewport's accessor.
class UAudioSubsystem : public UObject, public FExec {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void SetViewport(UViewport *Viewport);  // +0x60
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30();
    virtual void VirtualSlot31(); virtual void VirtualSlot32(); virtual void VirtualSlot33();
    virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void unk_98();                          // +0x98: called when the engine browses
    virtual void VirtualSlot39(); virtual void VirtualSlot40(); virtual void VirtualSlot41();
    virtual void VirtualSlot42(); virtual void VirtualSlot43(); virtual void VirtualSlot44();
    virtual void VirtualSlot45(); virtual void VirtualSlot46(); virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual UViewport *GetViewport();               // +0xc4
    virtual void VirtualSlot50(); virtual void VirtualSlot51(); virtual void VirtualSlot52();
    virtual void VirtualSlot53(); virtual void VirtualSlot54(); virtual void VirtualSlot55();
    virtual void VirtualSlot56(); virtual void VirtualSlot57(); virtual void VirtualSlot58();
    virtual void VirtualSlot59(); virtual void VirtualSlot60(); virtual void VirtualSlot61();
    virtual void VirtualSlot62(); virtual void VirtualSlot63(); virtual void VirtualSlot64();
    virtual void VirtualSlot65(); virtual void VirtualSlot66(); virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void unk_114();                         // +0x114: called when travel begins
};

// A part of the engine that takes a turn each frame.
class USubsystem : public UObject, public FExec {
public:
    virtual void Tick(FLOAT DeltaSeconds);          // +0x58
};

// Engine.Engine. The slot names follow what the game engine's own functions do.
class UEngine : public UObject, public FExec {
public:
    virtual void Tick(FLOAT DeltaSeconds);          // +0x58
    virtual void Init();                            // +0x5c
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual void VirtualSlot27(); virtual void VirtualSlot28(); virtual void VirtualSlot29();
    virtual void VirtualSlot30(); virtual void VirtualSlot31();
    virtual void Draw(UViewport *Viewport, UBOOL bBlit, BYTE *HitData, INT *HitSize);   // +0x80
    virtual void VirtualSlot33(); virtual void VirtualSlot34(); virtual void VirtualSlot35();
    virtual void VirtualSlot36(); virtual void VirtualSlot37(); virtual void VirtualSlot38();
    virtual void VirtualSlot39(); virtual void VirtualSlot40();
    virtual void SetProgress(const TCHAR *Title, const TCHAR *Text, FLOAT Seconds);     // +0xa4
    virtual void VirtualSlot42(); virtual void VirtualSlot43(); virtual void VirtualSlot44();
    virtual void VirtualSlot45(); virtual void VirtualSlot46(); virtual void VirtualSlot47();

    BYTE             unk_2c[0x4];
    UClient         *Client;        // +0x30
    UAudioSubsystem *Audio;         // +0x34
    BYTE             unk_38[0x3c - 0x38];
    USubsystem      *unk_3c;        // +0x3c
    USubsystem      *unk_40;        // +0x40
    BYTE             unk_44[0x9c - 0x44];
    INT              unk_9c;        // +0x9c: cleared each frame
    BYTE             unk_a0[0x130 - 0xa0];
};

// A level that is still being joined over the network.
class UPendingLevel : public ULevelBase {
public:
    virtual void Tick(FLOAT DeltaSeconds);  // +0x58
    virtual void VirtualSlot23();
    virtual void SendJoin();        // +0x60, name inferred

    BYTE    unk_138[0x13c - 0x138];
    UBOOL   bSuccess;               // +0x13c, name inferred
    UBOOL   unk_140;                // +0x140
    UBOOL   unk_144;                // +0x144
    FString Error;                  // +0x148

    UPendingLevel(UEngine *InEngine, const FURL &InURL);
};

// The one kind of pending level: a connection to a server.
class UNetPendingLevel : public UPendingLevel {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UNetPendingLevel(UEngine *InEngine, const FURL &InURL);
    void *operator new(unsigned int Size, UObject *Outer, FName Name = NAME_None,
                       DWORD Flags = 0);
};

class UGameEngine : public UEngine {
public:
    virtual void Tick(FLOAT DeltaSeconds);
    virtual UBOOL Browse(FURL URL, const FTravelInfo *TravelInfo, FString &Error);      // +0xc0
    virtual ULevel *LoadMap(const FURL &URL, UPendingLevel *Pending,
                            const FTravelInfo *TravelInfo, FString &Error, UBOOL unk_5);  // +0xc4
    virtual void SaveGame(INT Position);            // +0xc8
    virtual void CancelPending();                   // +0xcc
    virtual void PaintProgress();                   // +0xd0
    virtual void VirtualSlot53(); virtual void VirtualSlot54();
    virtual void NotifyLevelChange();               // +0xdc

    ULevel        *GLevel;          // +0x130
    ULevel        *GEntry;          // +0x134
    UPendingLevel *GPendingLevel;   // +0x138
    FURL           LastURL;         // +0x13c
};

// Gives every viewport of the client a player in the level; name invented, RVA 0xe8fa0.
void SpawnViewportActors(UClient *Client, ULevel *Level, const FURL &URL);

#endif
