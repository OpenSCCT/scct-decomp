// game_engine_layout.h -- the game engine and what it drives: client, viewports, levels
//
// Class names come from the class registrations. Members without a script name are ours. Offsets
// come from the retail functions between 0xe8fa0 and 0xef152 (Versus file offsets).
#ifndef VERSUS_ENGINE_GAME_ENGINE_LAYOUT_H
#define VERSUS_ENGINE_GAME_ENGINE_LAYOUT_H

#include "../object/objects.h"
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/exec.h"
#include "../core/core_globals.h"
#include "../core/feedback_context.h"
#include "../core/file_manager.h"
#include "../math/core_math.h"
#include "../core/mem_cache.h"
#include "url_copy.h"
#include "../actor/net_role.h"
#include "../actor/actor_types.h"
#include "interactions.h"
#include "../sound/audio_subsystem.h"
#include "../core/qword.h"
#include "../net/channels.h"
#include "../net/net_driver.h"
#include "../object/system_object.h"

double __cdecl appSeconds();

class UViewport;
class ULevel;
class UEngine;
class UGameEngine;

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

extern UObject *GObjTransientPkg;
inline UObject *GetTransientPackage() { return GObjTransientPkg; }

// Hands an address to the web browser.
void appLaunchURL(const TCHAR *URL, const TCHAR *Parms, FString *Error);

// Writes the objects of a package that Base reaches to a file; RVA 0x1baa0.
UBOOL __cdecl SavePackage(UObject *InOuter, UObject *Base, DWORD TopLevelFlags,
                          const TCHAR *Filename, FOutputDevice *Error, ULinkerLoad *Conform);

// The warning device is one.
inline FFeedbackContext *SlowTasks() { return (FFeedbackContext *)GWarn; }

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

    UClass *GetActorClass() const { return Class; }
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

class FNetworkNotify;               // who hears about new connections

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
    // RVA 0x130cc0
    void Tick(ELevelTick TickType, FLOAT DeltaSeconds);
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

    virtual void ReadInput(FLOAT DeltaSeconds); virtual void VirtualSlot23(); virtual void RumblePadStart();
    virtual void RumblePadStop(); virtual void RumblePadUpdate(); virtual void RumblePadTime();
    virtual void RumbleEnable(); virtual void RumblePadTest(); virtual void VirtualSlot30();
    virtual void VirtualSlot31(); virtual void GetLockedPad(); virtual void VirtualSlot33();
    virtual void Lock(); virtual void Unlock(); virtual void Present();
    virtual void SetDrag();
    virtual UBOOL IsFullscreen();                   // +0x98, name inferred
    virtual void ResizeViewport(); virtual void SetModeCursor(); virtual void UpdateWindowFrame();
    virtual void OpenWindow(); virtual void CloseWindow(); virtual void UpdateInput();
    virtual void GetWindow(); virtual void VirtualSlot46();
    // Name inferred: takes the mouse from the desktop or gives it back.
    virtual void SetMouseCapture(UBOOL unk_1, UBOOL unk_2, UBOOL unk_3);    // +0xbc

    UCanvas    *Canvas;             // +0x68, type inferred
    BYTE        unk_6c[0x114 - 0x6c];
    INT         unk_114;            // +0x114
    BYTE        unk_118[0x11c - 0x118];
    ETravelType TravelType;         // +0x11c
    FString     TravelURL;          // +0x120
    UBOOL       bTravelItems;       // +0x12c
};

class UClient : public UObject, public FExec {
public:
    virtual void VirtualSlot22(); virtual void Flush(); virtual void UpdateGamma();
    virtual void RestoreGamma(); virtual void ShowViewportWindows(); virtual void EnableViewportWindows();
    virtual void Tick();                // +0x70

    TArray<UViewport *> Viewports;      // +0x2c
    BYTE                unk_38[0x64 - 0x38];
    FLOAT               MinDesiredFrameRate;    // +0x64, role inferred
    BYTE                unk_68[0xa4 - 0x68];
    UInteractionMaster *InteractionMaster;      // +0xa4
};

// Engine.Engine. The slot names follow what the game engine's own functions do.
class UEngine : public UObject, public FExec {
public:
    virtual void Tick(FLOAT DeltaSeconds);          // +0x58
    virtual void Init();                            // +0x5c
    virtual void BrowseInitialMap(); virtual void Exit(); virtual void VirtualSlot26();
    virtual void Flush(); virtual void UpdateGamma(); virtual void RestoreGamma();
    virtual void Key(); virtual void InputEvent();
    virtual void Draw(UViewport *Viewport, UBOOL bBlit, BYTE *HitData, INT *HitSize);   // +0x80
    virtual void MouseDelta(); virtual void VirtualSlot34(); virtual void VirtualSlot35();
    virtual void VirtualSlot36(); virtual void VirtualSlot37(); virtual void SetClientTravel();
    virtual void ChallengeResponse(); virtual void GetMaxTickRate();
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
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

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
