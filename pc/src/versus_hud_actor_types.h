// versus_hud_actor_types.h -- the actors, controllers and match state the HUD pages read
//
// Member names and offsets are the ones the retail script packages reflect.
#ifndef VERSUS_HUD_ACTOR_TYPES_H
#define VERSUS_HUD_ACTOR_TYPES_H

#include "versus_build.h"
#include "unreal_math.h"
#include "unreal_containers.h"

enum EName {
#define REGISTER_NAME(symbol, index, flags, text) NAME_##symbol = index,
#include "versus_hardcoded_names.inl"
#undef REGISTER_NAME
};

class FName {
public:
    INT Index;
    FName(EName Name) : Index(Name) {}
};

class UClass;
class UFunction;
class USound;

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
};

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const struct FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

class UObject : public FUnknown {
public:
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);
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

    UBOOL IsA(const UClass *Base) const;
    UBOOL IsInState(FName StateName) const;
    UFunction *FindFunctionChecked(FName InName, INT Global);

    BYTE unk_4[0xc - 0x4];
    struct FStateFrame *StateFrame;
    BYTE unk_10[0x20 - 0x10];
    FName Name;
    UClass *Class;
};

class UState : public UObject {
public:
    UState *GetSuperState() const { return SuperField; }

    UState *SuperField;
};

// The state a script object is in; the part before StateNode is its execution frame.
struct FStateFrame {
    BYTE unk_0[0x18];
    UState *StateNode;
};

// UObject::IsInState: whether the current state is StateName or extends it.
inline UBOOL UObject::IsInState(FName StateName) const
{
    for (UState *State = StateFrame ? StateFrame->StateNode : 0; State; State = State->GetSuperState())
        if (State->Name.Index == StateName.Index)
            return 1;
    return 0;
}

// Every class has a prime, and a product of its own prime with those of its super classes.
class UClass : public UState {
public:
    BYTE unk_2c[0x10c - 0x2c];
    DWORD Prime;
    DWORD PrimeProduct;
};

inline UBOOL UObject::IsA(const UClass *Base) const
{
    return (!Base || Class == Base) ? 1 : Class->PrimeProduct % Base->Prime == 0;
}

class UAudioSubsystem : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void StopSound(class AActor *Actor, USound *Sound);
};

class UEngine : public UObject {
public:
    BYTE unk_28[0x34 - 0x28];
    UAudioSubsystem *Audio;
};

class ULevel : public UObject {
public:
    BYTE unk_28[0xf0 - 0x28];
    UEngine *Engine;
    BYTE unk_f4[0x190 - 0xf4];
    DOUBLE TimeSeconds;
};

class AActor : public UObject {
public:
    BYTE unk_28[0x1a0 - 0x28];
    class ALevelInfo *Level;
    ULevel *XLevel;
    BYTE unk_1a8[0x2f8 - 0x1a8];
};

class AGameInfo : public AActor {
public:
    BYTE unk_2f8[0x380 - 0x2f8];
    INT NumPlayers;
};

class ALevelInfo : public AActor {
public:
    BYTE unk_2f8[0x4dc - 0x2f8];
    AGameInfo *Game;
};

class ATeamInfo : public AActor {
public:
    BYTE TeamName[0x304 - 0x2f8];
    INT Size;
    BYTE Score[4];
    INT TeamIndex;
    BYTE unk_310[0x324 - 0x310];
};

class ASTeamInfo : public ATeamInfo {
public:
    BYTE unk_324[0x348 - 0x324];
    TArray<FString> aTipStrings;
    BYTE unk_354[0x370 - 0x354];
    INT iNBGadgets;
};

class APlayerReplicationInfo : public AActor {
public:
    BYTE unk_2f8[0x310 - 0x2f8];
    FString PlayerName;
    BYTE unk_31c[0x3c8 - 0x31c];
    ATeamInfo *Team;
    BYTE unk_3cc[0x3ec - 0x3cc];
    INT NumLives;
    BYTE unk_3f0[0x448 - 0x3f0];
    BITFIELD IsChatting : 1;
    BITFIELD bAdmin : 1;
    BITFIELD bIsSpectator : 1;
    BITFIELD bOnlySpectator : 1;
};

// Core.Object.EGameMode
enum EGameMode {
    GM_Undefined, GM_Extraction, GM_Sabotage, GM_Neutralization,
    GM_DiskHunt, GM_Multi, GM_DeathMatch
};

class AGameReplicationInfo : public AActor {
public:
    BYTE unk_2f8[0x318 - 0x2f8];
    INT ElapsedTime;
    BYTE unk_31c[0x324 - 0x31c];
    INT TimeLimit;
    INT TotalTeamLives[2];
    BYTE unk_330[0x33c - 0x330];
    INT NumObjectives;
    BYTE unk_340[0x354 - 0x340];
    INT NumDisks;
    INT NumDisksToWin;
    BYTE unk_35c[0x370 - 0x35c];
    ATeamInfo *Teams[2];
    FString ServerName;
    BYTE unk_384[0x3be - 0x384];
    BYTE GameMode;
};

class AInventory : public AActor {
public:
    BYTE unk_2f8[0x338 - 0x2f8];
};

class ASGadget : public AInventory {
public:
    BYTE unk_338[0x350 - 0x338];
};

class ASGadGasMask : public ASGadget {
public:
    BYTE TextCanUseGasMask[0x35c - 0x350];
    FLOAT MaskDuration;
};

class ASGadHeartBeatSensor : public ASGadget {
public:
    BYTE Snd_Activation[4];
    USound *Snd_Check;
    USound *Snd_DetectedPawn;
    BYTE unk_35c[0x368 - 0x35c];
    INT StateOfDetect;
};

extern UClass ASGadGasMask_PrivateStaticClass;
extern UClass ASGadHeartBeatSensor_PrivateStaticClass;

class ASWeapon : public AInventory {
public:
    INT Ammo;
    INT MaxAmmo;
    BYTE unk_340[0x37c - 0x340];
};

class ASWeaponDefense : public ASWeapon {
public:
    BYTE unk_37c[0x424 - 0x37c];
    INT ClipAmmo;
};

class APawn : public AActor {
public:
    BYTE unk_2f8[0x46c - 0x2f8];
    APlayerReplicationInfo *PlayerReplicationInfo;
    BYTE unk_470[0x4b0 - 0x470];
};

class ASBasePawn : public APawn {
public:
    BYTE unk_4b0[0x604 - 0x4b0];
    AActor *UsedObject;
    BYTE unk_608[0xa84 - 0x608];
    ASWeapon *MyWeapon;
    BYTE unk_a88[0xa90 - 0xa88];
    ASGadget *SelectedGadget;
    AActor *CurrentRainVolume;
    BYTE unk_a98[0xab4 - 0xa98];
    BYTE WeaponLoaded;
    BYTE unk_ab5[0xae4 - 0xab5];
    BITFIELD bKeepLocalVandammePos : 1;
    BITFIELD bGasMask : 1;
    BITFIELD bPoisonned : 1;
    BYTE unk_ae8[0xaf0 - 0xae8];
    BITFIELD unk_af0_0 : 21;
    BITFIELD bSleeping : 1;
};

class AHUD : public AActor {
public:
    BYTE unk_2f8[0x498 - 0x2f8];
    BITFIELD bPerturbation : 1;
    BITFIELD unk_498_1 : 5;
    BITFIELD bHideHUD : 1;
    BITFIELD bShutDown : 1;
};

class ASHud : public AHUD {
public:
    UBOOL eventIsInSticky();
    UBOOL eventIsInCamNetwork();

    BYTE unk_49c[0x894 - 0x49c];
    BITFIELD bSplashBloodStart : 1;
    BITFIELD bProjection : 1;
    BITFIELD bNeigeDisp : 1;
};

class APlayerController;

class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    APlayerController *Actor;
};

class UViewport : public UPlayer {
};

class AController : public AActor {
public:
    BYTE PreviousState[0x2fc - 0x2f8];
    APawn *Pawn;
    BYTE unk_300[0x388 - 0x300];
    APlayerReplicationInfo *PlayerReplicationInfo;
    BYTE unk_38c[0x3c4 - 0x38c];
};

class APlayerController : public AController {
public:
    BYTE unk_3c4[0x4a4 - 0x3c4];
    UPlayer *Player;
    BYTE unk_4a8[0x52c - 0x4a8];
    AHUD *myHUD;
    BYTE unk_530[0x598 - 0x530];
    AGameReplicationInfo *GameReplicationInfo;
    BYTE unk_59c[0x5f0 - 0x59c];
    BITFIELD unk_5f0_0 : 11;
    BITFIELD bCaptureRemanence : 1;
    BYTE unk_5f4[0x604 - 0x5f4];
};

class ASInteractionManager;

class ASPlayerController : public APlayerController {
public:
    UBOOL eventIsSpectating();
    UBOOL eventCanInteract();
    INT eventGetObjectivesLeft();

    BYTE unk_604[0x77c - 0x604];
    ASBasePawn *SpecTarget;
    BYTE SPawnType;
    BYTE unk_781[0x794 - 0x781];
    ASInteractionManager *IManager;
    BYTE unk_798[0x990 - 0x798];
    FLOAT fRespawnDate;
    BYTE unk_994[0xc3c - 0x994];
    BITFIELD unk_c3c_0 : 25;
    BITFIELD bGameEnded : 1;
    BITFIELD unk_c3c_26 : 6;
    BITFIELD unk_c40_0 : 5;
    BITFIELD bFastSpeed : 1;
};

#endif
