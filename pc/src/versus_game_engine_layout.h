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

class FTravelInfo;                  // what players carry along; layout unknown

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
    BYTE              unk_1a4[0x1d4 - 0x1a4];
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
    BYTE  unk_3b4[0x49c - 0x3b4];
    INT   HubStackLevel;            // +0x49c
    BYTE  LevelAction;              // +0x4a0
    BYTE  unk_4a1[0x4a8 - 0x4a1];
    BYTE  NetMode;                  // +0x4a8
};

enum ENetMode { NM_Standalone, NM_DedicatedServer, NM_ListenServer, NM_Client };

enum { LEVACT_None, LEVACT_Loading, LEVACT_Saving, LEVACT_Connecting };

class APlayerController : public AActor {
};

// Engine.Player: the owner of a player controller, a viewport or a connection.
class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    APlayerController *Actor;       // +0x30
};

class UNetDriver;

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
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void TickDispatch(FLOAT DeltaTime);     // +0x70

    BYTE                     unk_28[0x4];
    TArray<UNetConnection *> ClientConnections;     // +0x2c
    UNetConnection          *ServerConnection;      // +0x38
    BYTE                     unk_3c[0x90 - 0x3c];
    INT                      MaxClientRate;         // +0x90, role inferred
    INT                      unk_94;                // +0x94
    FNetSpeedLimits          ClientLimits;          // +0x98
    FNetSpeedLimits          ListenLimits;          // +0xb4
    FNetSpeedLimits          DedicatedLimits;       // +0xd0
    BYTE                     unk_ec[0x4];
    double                   PingResetTime;         // +0xf0, name invented

    void ResetConnectionPing();
};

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
    BYTE    unk_138[0x3a4c - 0x138];
    AActor *FirstDeleted;           // +0x3a4c

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
    ULevel();
    void CompactLists();            // name invented, RVA 0x11aa80
    void CleanupDestroyed(UBOOL bForce);
    APlayerController *SpawnPlayActor(UPlayer *Player, ENetRole RemoteRole, const FURL &URL,
                                      FString &Error);
};

class UViewport : public UPlayer {
public:
    BYTE unk_34[0x114 - 0x34];
    INT  unk_114;                   // +0x114
};

class UClient : public UObject, public FExec {
public:
    TArray<UViewport *> Viewports;  // +0x2c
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
    BYTE             unk_38[0x130 - 0x38];
};

// A level that is still being joined over the network.
class UPendingLevel : public ULevelBase {
public:
    BYTE    unk_138[0x10];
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
