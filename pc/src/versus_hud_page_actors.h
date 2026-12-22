// versus_hud_page_actors.h -- the containers, actors, controllers and match state the in-game HUD pages read
//
// Member names and offsets are the ones the retail script packages reflect.
#ifndef VERSUS_HUD_PAGE_ACTORS_H
#define VERSUS_HUD_PAGE_ACTORS_H

#include "versus_build.h"
#include "unreal_math.h"
#include "versus_malloc.h"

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

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (*this)(i).~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

// A dynamic string: an array of TCHAR that includes the terminating zero.
class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const ANSICHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    UBOOL operator==(const FString &Other) const;
    UBOOL operator!=(const FString &Other) const;
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    static FString __cdecl Printf(const TCHAR *Format, ...);
};

class UClass;
class UFunction;
class USound;
class UPrimitive;
class UMaterial;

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

    BYTE unk_4[0x20 - 0x4];
    FName Name;
    UClass *Class;
};

class UField : public UObject {
public:
    UField *SuperField;
};

class UClass : public UField {
};

struct FCheckResult;

class ULevel : public UObject {
public:
    UBOOL SingleLineCheck(FCheckResult &Hit, class AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);

    BYTE unk_28[0x5c - 0x28];
    TArray<class APawn *> Pawns;
    BYTE unk_68[0x190 - 0x68];
    DOUBLE TimeSeconds;
};

extern const FVector &GMath_Zero;

struct FIteratorList {
    FIteratorList *Next;

    FIteratorList(FIteratorList *InNext) : Next(InNext) {}
};

struct FIteratorActorList : public FIteratorList {
    AActor *Actor;

    FIteratorActorList(FIteratorList *InNext, AActor *InActor)
        : FIteratorList(InNext), Actor(InActor) {}
};

// What a line check hit.
struct FCheckResult : public FIteratorActorList {
    FVector Location;
    FVector Normal;
    UPrimitive *Primitive;
    FLOAT Time;
    INT Item;
    UMaterial *Material;
    INT unk_30;
    INT unk_34;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

class UMeshInstance : public UObject {
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    INT FindBoneIndex(FName BoneName);
    FCoords GetBoneCoords(DWORD BoneIndex, DWORD Flags);
};

class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class AActor : public UObject {
public:
    ULevel *GetLevel() const { return XLevel; }

    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0x1a0 - 0x8c];
    class ALevelInfo *Level;
    ULevel *XLevel;
    BYTE unk_1a8[0x1bc - 0x1a8];
    UMesh *Mesh;
    BYTE unk_1c0[0x1d4 - 0x1c0];
    UMeshInstance *MeshInstance;
    BYTE unk_1d8[0x2f8 - 0x1d8];
};

class ATeamInfo : public AActor {
public:
    BYTE unk_2f8[0x30c - 0x2f8];
    INT TeamIndex;
    BYTE unk_310[0x324 - 0x310];
};

class ASTeamInfo : public ATeamInfo {
public:
    BYTE unk_324[0x370 - 0x324];
    INT iNBGadgets;
};

class APlayerReplicationInfo : public AActor {
public:
    BYTE unk_2f8[0x310 - 0x2f8];
    FString PlayerName;
    BYTE unk_31c[0x3c8 - 0x31c];
    ATeamInfo *Team;
    BYTE unk_3cc[0x3e4 - 0x3cc];
    INT iNbObjectivesTaken;
    BYTE unk_3e8[4];
    INT NumLives;
    BYTE unk_3f0[0x414 - 0x3f0];
    INT Kills;
    BYTE unk_418[0x448 - 0x418];
    BITFIELD IsChatting : 1;
    BITFIELD bAdmin : 1;
    BITFIELD bIsSpectator : 1;
    BITFIELD bOnlySpectator : 1;
    BITFIELD unk_448_4 : 10;
    BITFIELD bIAmServer : 1;
};

// Core.Object.EGameMode
enum EGameMode {
    GM_Undefined, GM_Extraction, GM_Sabotage, GM_Neutralization,
    GM_DiskHunt, GM_Multi, GM_DeathMatch
};

class AGameReplicationInfo : public AActor {
public:
    BYTE unk_2f8[0x310 - 0x2f8];
    BITFIELD unk_310_0 : 6;
    BITFIELD ServerOnly : 1;
    INT RemainingTime;
    INT ElapsedTime;
    BYTE unk_31c[0x3ac - 0x31c];
    TArray<APlayerReplicationInfo *> PRIArray;
    BYTE unk_3b8[0x3be - 0x3b8];
    BYTE GameMode;
};

class AInventory : public AActor {
public:
    FString ItemName;
    BYTE unk_304[0x310 - 0x304];
    FString MagmaIconName;
    BYTE unk_31c[0x330 - 0x31c];
    INT Charge;
    BYTE unk_334[0x338 - 0x334];
};

class ASGadget : public AInventory {
};

class ASWeapon : public AInventory {
};

class APawn : public AActor {
public:
    BYTE unk_2f8[0x40c - 0x2f8];
    INT Health;
    BYTE unk_410[0x4b0 - 0x410];
};

class ASBasePawn : public APawn {
public:
    static UClass PrivateStaticClass;

    BYTE unk_4b0[0x604 - 0x4b0];
    AActor *UsedObject;
    BYTE unk_608[0xa84 - 0x608];
    ASWeapon *MyWeapon;
    BYTE unk_a88[0xa90 - 0xa88];
    ASGadget *SelectedGadget;
    BYTE unk_a94[0xab4 - 0xa94];
    BYTE WeaponLoaded;
    BYTE unk_ab5[0xadb - 0xab5];
    BYTE SPawnType;
    BYTE unk_adc[0xae4 - 0xadc];
    BITFIELD bKeepLocalVandammePos : 1;
    BITFIELD bGasMask : 1;
    BITFIELD bPoisonned : 1;
    BYTE unk_ae8[0xaf0 - 0xae8];
    BITFIELD unk_af0_0 : 14;
    BITFIELD bLyingOnGround : 1;
    BITFIELD unk_af0_15 : 17;
    BITFIELD bSpyBulletOn : 1;
};

// SBase.SObjective
class ASObjective : public AActor {
public:
    static UClass PrivateStaticClass;

    BYTE unk_2f8[0x338 - 0x2f8];
    FLOAT MinTriggerTime;
};

// SBase.SCamNetwork, a camera the mercenaries look through
class ASCamNetwork : public AActor {
public:
    BYTE unk_2f8[0x3c8 - 0x2f8];
    FString CamName;
    BYTE unk_3d4[0x3d8 - 0x3d4];
    FString tCamAlreadyInUse;
    ASBasePawn *aUsedByPawn;
};

class AHUD : public AActor {
public:
    BYTE unk_2f8[0x45c - 0x2f8];
    FLOAT BallisticValue;
    BYTE unk_460[0x468 - 0x460];
    FLOAT fDistanceUnit;
    BYTE unk_46c[0x49c - 0x46c];
};

struct FStackedMessage {
    FString Message;
    FLOAT StartedTime;
    INT StayInStackTime;
    BYTE prio;
};

class ASHud : public AHUD {
public:
    BYTE unk_49c[0x4b8 - 0x49c];
    TArray<FStackedMessage> MessageStack;
    TArray<FStackedMessage> AuxiliaryMessageStack;
    TArray<FStackedMessage> GameMessageQueue;
    TArray<FStackedMessage> InfoMessageStack;
    FStackedMessage ReticuleMessage;
    TArray<AActor *> ActorToDraw;
    BYTE unk_50c[0x6a0 - 0x50c];
    FVector SpotReticule;
    BYTE unk_6ac[0x76c - 0x6ac];
    FLOAT GameMessageStartTime;
    FLOAT GameMessageEndTime;
    FLOAT MessageMustStayTime;
    BYTE unk_778[0x800 - 0x778];
    INT GameMessageDisplayTime;
    BYTE unk_804[0x894 - 0x804];
    BITFIELD unk_894_0 : 10;
    BITFIELD bShowConnectedPlayers : 1;
};

// The places of the mouse wheel in LocalizedKeyName.
enum EMouseWheelKey {
    KEY_MouseWheelUp = 236,
    KEY_MouseWheelDown = 237
};

class UBaseGUIController : public UObject {
public:
    BYTE unk_28[0x34 - 0x28];
    FString LocalizedKeyName[256];
};

class APlayerController;

class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    APlayerController *Actor;
    BYTE unk_34[0x64 - 0x34];
    UBaseGUIController *GUIController;
};

class AController : public AActor {
public:
    BYTE unk_2f8[0x2fc - 0x2f8];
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
    BYTE unk_59c[0x5d0 - 0x59c];
    FLOAT fDateLastShootedPawn;
    BYTE unk_5d4[0x604 - 0x5d4];
};

// SBase.SInteractObject, one thing a player can do with an object
class ASInteractObject : public AActor {
public:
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
    virtual void VirtualSlot33();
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
    virtual UBOOL IsUsableBy(class ASPlayerController *User);   // invented name

    BYTE unk_2f8[0x304 - 0x2f8];
    FString Description;
};

class ASInteractionManager : public AActor {
public:
    bool HasUsableInteractions();

    ASInteractObject *Interactions[15];
    INT NbObjects;
    INT SelectedInteractions;
};

class ASPlayerController : public APlayerController {
public:
    UBOOL CanListenSpyBulletedGuy() const { return bCanListenSpyBulletedGuy; }
    UBOOL CanTalkToGuy() const { return bCanTalkToGuy; }

    BYTE unk_604[0x658 - 0x604];
    USound *Snd_OpenInteraction;
    BYTE unk_65c[0x774 - 0x65c];
    ASBasePawn *SBPawn;
    BYTE unk_778[0x780 - 0x778];
    BYTE SPawnType;
    BYTE unk_781[0x784 - 0x781];
    AActor *VoiceChatTarget;
    BYTE unk_788[0x794 - 0x788];
    ASInteractionManager *IManager;
    BYTE unk_798[0xaa0 - 0x798];
    FLOAT fBinocularVisionFOV;
    BYTE unk_aa4[0xae4 - 0xaa4];
    FLOAT BinocularHoldBreathTime;
    BYTE unk_ae8[0xb7c - 0xae8];
    FLOAT fDistToTalkWhenOnGround;
    BYTE unk_b80[0xc1c - 0xb80];
    BYTE bHoldBreath;
    BYTE unk_c1d[0xc21 - 0xc1d];
    BYTE bUsing;
    BYTE unk_c22[0xc38 - 0xc22];
    BITFIELD unk_c38_0 : 2;
    BITFIELD bCanListenSpyBulletedGuy : 1;
    BITFIELD bCanTalkToGuy : 1;
};

// SBase.SPlayerProfile
class USPlayerProfile : public UObject {
public:
    BYTE unk_28[0xbc - 0x28];
    BITFIELD bDisplayHelpInGame : 1;
    BITFIELD unk_bc_1 : 4;
    BITFIELD bKeyboardConfigHasChanged : 1;
};

// SBase.SPersistentData
class USPersistentData : public UObject {
public:
    BYTE unk_28[0x7c - 0x28];
    USPlayerProfile *PlayerProfile;
};

APlayerController *GetMgmPlayerController();
USPersistentData *GetMgmPersistentData();
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src);
INT appStricmp(const TCHAR *A, const TCHAR *B);
TCHAR *IntToString(INT Value);
ANSICHAR *appToAnsi(const TCHAR *Src, ANSICHAR *Dest);
const TCHAR *LocalizeMgm(FName Name);
const TCHAR *LocalizeMgm(FName Key, FName Section);

#endif
