// versus_pawn_action_events.h -- Versus pawn action, event, and script lookup types.
#ifndef VERSUS_PAWN_ACTION_EVENTS_H
#define VERSUS_PAWN_ACTION_EVENTS_H

#include "versus_build.h"
#include "unreal_types.h"
#ifndef VERSUS_PAWN_COLLISION_MATH_H
#include "unreal_math.h"
#endif
#if !defined(VERSUS_ARRAYS_H) && !defined(VERSUS_STATS_ARRAYS_H)
#include "unreal_containers.h"
#endif

#ifndef VERSUS_NAME_H
enum EName {
#define REGISTER_NAME(symbol, index, flags, text) NAME_##symbol = index,
#include "versus_hardcoded_names.inl"
#undef REGISTER_NAME
};

class FName {
public:
    INT Index;
    FName() {}
    INT GetIndex() const { return Index; }
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    FName(EName Name) : Index(Name) {}
};

#endif

class UFunction;
class AActor;
class AController;
struct FGuid;

class __declspec(novtable) FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
};
struct FFrame : public FOutputDevice {
    class UStruct *Node;
    class UObject *Object;
    BYTE *Code;
    BYTE *Locals;

    void Step(UObject *Context, void *const Result);
};

class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

class UObject : public FUnknown {
public:
    void execTurnAroundAxis(FFrame &Stack, void *const Result);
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

    static UObject *StaticAllocateObject(class UClass *ObjectClass, UObject *Outer, FName Name,
        DWORD Flags, UObject *Template, FOutputDevice *Error, UObject *Ptr, UObject *SubobjectRoot);
    static UObject *StaticFindObject(class UClass *ObjectClass, UObject *InOuter, FName Package,
                                     FName Group, FName ObjectName, UBOOL ExactClass);
    FName GetFName() const { return Name; }
    const TCHAR *GetName() const;
    UBOOL IsA(class UClass *SomeBase) const;
    UBOOL IsInState(FName StateName) const;
    UObject *FindInStateOrClass(FName InName, INT Global);
    UFunction *FindFunctionChecked(FName InName, INT Global);
    INT Index;
    BYTE unk_8[4];
    struct FStateFrame *StateFrame;
    BYTE unk_10[8];
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    class UClass *Class;
};

struct FPropertyRetirement;
class UPackageMap;
class UActorChannel;
class UProperty;

class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel);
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
    virtual void setPhysics(BYTE NewPhysics, AActor *NewFloor, const FVector &FloorNormal);
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void PlayAnim(INT Channel, FName Sequence, FLOAT Rate = 1.f, FLOAT TweenTime = .1f,
                          UBOOL bLoop = 0, UBOOL bBackwards = 0, UBOOL bContinueAtFrame = 0,
                          INT Extra = 0);
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();

    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    FVector Velocity;
    BYTE unk_98[0xbc - 0x98];
    FVector PrePivot;
    BYTE unk_c8[0xe0 - 0xc8];
    FRotator Rotation;
    BYTE unk_ec[0xf8 - 0xec];
    FLOAT LightBrightness;
    BYTE unk_fc[4];
    class UStaticMesh *StaticMesh;
    AActor *Owner;
    AActor *Base;
    BYTE unk_10c[0x12c - 0x10c];
    struct FDynamicActor *ActorRenderData;
    class FDynamicLight *LightRenderData;
    BYTE unk_134[0x1a0 - 0x134];
    class ALevelInfo *Level;
    class ULevel *XLevel;
    BYTE unk_1a8[0x1bc - 0x1a8];
    class UMesh *Mesh;
    BYTE unk_1c0[0x1d4 - 0x1c0];
    class UMeshInstance *MeshInstance;
    BYTE unk_1d8[0x210 - 0x1d8];
    TArray<class FProjectorRenderInfo *> Projectors;
    TArray<struct FStaticProjectorInfo *> StaticProjectors;
    BYTE unk_228[0x268 - 0x228];
    FLOAT CollisionRadius;
    FLOAT CollisionHeight;
    BYTE unk_270[0x2d1 - 0x270];
    BYTE LightType;
    BYTE LightEffect;
    BYTE unk_2d3[0x2d8 - 0x2d3];
    BYTE Physics;
    BYTE DrawType;
    BYTE unk_2da[3];
    BYTE RemoteRole;
    BYTE Role;
    BYTE unk_2df[0x2e8 - 0x2df];
    BITFIELD unk_2e8_b0 : 11;
    BITFIELD bStatic : 1;
    BITFIELD unk_2e8_b12 : 3;
    BITFIELD bDeleteMe : 1;
    BITFIELD bTicked : 1;
    BITFIELD bDynamicLight : 1;
    BITFIELD unk_2e8_b18 : 6;
    BITFIELD bWorldGeometry : 1;
    BITFIELD unk_2e8_b25 : 7;
    BITFIELD unk_2ec_b0 : 6;
    BITFIELD bSkipActorPropertyReplication : 1;
    BITFIELD unk_2ec_b7 : 10;
    BITFIELD UsesLightBeam : 1;
    BITFIELD unk_2ec_b18 : 10;
    BITFIELD bUseLightingFromBase : 1;
    BITFIELD bIgnoreEchelonLighting : 1;
    BITFIELD bIgnoreDynamicEchelonLighting : 1;
    BITFIELD unk_2ec_b31 : 1;
    BITFIELD unk_2f0_0 : 13;
    BITFIELD bCollideWorld : 1;
    BITFIELD unk_2f0_14 : 17;
    BITFIELD bNetInitial : 1;
    BYTE unk_2f4[4];

    void SetCollision(UBOOL CollideActors, UBOOL BlockActors, UBOOL BlockPlayers);
    class ULevel *GetLevel() const { return XLevel; }
    FDynamicLight *GetLightRenderData();
    AActor *GetLightingActor();
    void SetCollisionSize(FLOAT NewRadius, FLOAT NewHeight);
    void FadeChannels(INT Start, INT End, FLOAT Amount);
};

class AController : public AActor {
public:
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual UBOOL IsLocalPlayerController();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();

    BYTE unk_2f8[4];
    class APawn *Pawn;
    BYTE unk_300[0x308 - 0x300];
    FLOAT FovAngle;
    BYTE unk_30c[0x388 - 0x30c];
    class APlayerReplicationInfo *PlayerReplicationInfo;
    BYTE unk_38c[0x3c4 - 0x38c];
};

class APlayerController : public AController {
public:
    virtual void PlayerCalcView(AActor *&ViewActor, FVector &CameraLocation, FRotator &CameraRotation, UBOOL Flag);
    BYTE unk_3c4[0x410 - 0x3c4];
    FVector FlashScale, FlashFog;
    BYTE unk_428[0x4fc - 0x428];
    INT RendMap;
    BYTE unk_500[0x518 - 0x500];
    FLOAT SquintingFactor;
    BYTE unk_51c[0x524 - 0x51c];
    FLOAT RemanenceBlendFactor;
    BYTE unk_528[4];
    class AHUD *myHUD;
    BYTE unk_530[0x598 - 0x530];
    class AGameReplicationInfo *GameReplicationInfo;
    BYTE unk_59c[0x5f0 - 0x59c];
    BITFIELD unk_5f0_0 : 11;
    BITFIELD bCaptureRemanence : 1;
    BITFIELD unk_5f0_12 : 20;
    BYTE unk_5f4[0x604 - 0x5f4];
};

class ASPlayerController : public APlayerController {
public:
    UBOOL eventIsSpectating();
    UBOOL eventCanInteract();
    INT eventGetObjectivesLeft();
    void eventClientStopRM(INT TheAction);
    BYTE CheckIfCanInteractWithMate(AActor *&MateFound, UBOOL ForHud);
    BYTE unk_604[0x794 - 0x604];
    class ASInteractionManager *IManager;
    BYTE unk_798[0xc70 - 0x798];
};

class APawn : public AActor {
public:
    void eventFirstPersonRender(class UCanvas *Canvas);
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void Crouch(UBOOL bClientSimulation);
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();

    BYTE unk_2f8[0x38c - 0x2f8];
    AController *Controller;
    BYTE unk_390[0x3dc - 0x390];
    FLOAT JumpZ;
    BYTE unk_3e0[0x20];
    FLOAT CrouchHeight;
    FLOAT CrouchRadius;
    BYTE unk_408[0x480 - 0x408];
    FLOAT BlendChangeTime;
    BYTE unk_484[0x4a8 - 0x484];
    BITFIELD initSlowReplication : 1;
    BITFIELD unk_4a8_b1 : 3;
    BITFIELD bWantsToCrouch : 1;
    BITFIELD bIsCrouched : 1;
    BITFIELD unk_4a8_b6 : 26;
    BYTE unk_4ac[4];
};

enum {
    SA_DMG_SPECIAL_LEFT = 49,
    SA_DMG_SPECIAL_RIGHT = 50,
    SA_DMG_SPECIAL_FRONT = 51,
    SA_DMG_SPECIAL_BACK = 52,
    SA_DMG_ELECTRIC = 53,
    SA_DMG_ELECTRIC_NOANIMS = 54,
    SA_DMG_HEAD = 57,
    SA_DMG_CHEST_BACK = 58,
    SA_DMG_CHEST_FRONT = 59,
    SA_DMG_CHEST_LEFT = 60,
    SA_DMG_CHEST_RIGHT = 61,
    SA_DMG_ARM_LEFT = 62,
    SA_DMG_ARM_RIGHT = 63,
    SA_DMG_LEG_LEFT = 64,
    SA_DMG_LEG_RIGHT = 65,
    SA_JUMP_ST_0H = 90,
    SA_JUMP_ST_2H = 91
};

enum PawnType { SPAWNOFFENSE, SPAWNDEFENSE };
enum IK_Type_ { IKT_WEAPONLOADED, IKT_NONE, IKT_GRAB_FIREMODE, IKT_BTW, IKT_PIPH, IKT_JCVD };

class ASBasePawn : public APawn {
public:
    BYTE unk_4b0[0x4bc - 0x4b0];
    FVector vMoveAfterRM;
    BYTE unk_4c8[0x58c - 0x4c8];
    FVector LastZipP;
    BYTE unk_598[0x5bc - 0x598];
    FVector vWallJumpDir;
    BYTE unk_5c8[0x62c - 0x5c8];
    class ASBasePawn *m_AttackTarget;
    ASBasePawn *m_AttackedBy;
    BYTE unk_634[0x644 - 0x634];
    INT rRotAfterRM;
    BYTE unk_648[0x6c0 - 0x648];
    class ASFlag *CarriedFlag;
    BYTE unk_6c4[0x718 - 0x6c4];
    BYTE IK_Type;
    BYTE unk_719[2];
    BYTE IK_TypeBeforeDamage;
    BYTE unk_71c[4];
    INT sAction;
    BYTE unk_724[0x75c - 0x724];
    FLOAT fBlendCoeffWalkAnim;
    BYTE unk_760[0x780 - 0x760];
    FName AWaitCrOut0;
    BYTE unk_784[0x79c - 0x784];
    FName AWaitCrOut2;
    BYTE unk_7a0[0x7b4 - 0x7a0];
    FName ADamageStChestBack0;
    FName ADamageStChestForward0;
    FName ADamageStChestLeft0;
    FName ADamageStChestRight0;
    FName ADamageStArmRight0;
    FName ADamageStArmLeft0;
    FName ADamageStLegLeft0;
    FName ADamageStLegRight0;
    FName ADamageStElectric0;
    FName ADamageStChestBack2;
    FName ADamageStChestForward2;
    FName ADamageStChestLeft2;
    FName ADamageStChestRight2;
    FName ADamageStArmRight2;
    FName ADamageStArmLeft2;
    FName ADamageStLegLeft2;
    FName ADamageStLegRight2;
    FName ADamageStElectric2;
    FName ADamageCrChestBack0;
    FName ADamageCrChestForward0;
    FName ADamageCrChestLeft0;
    FName ADamageCrChestRight0;
    FName ADamageCrArmRight0;
    FName ADamageCrArmLeft0;
    FName ADamageCrLegLeft0;
    FName ADamageCrLegRight0;
    FName ADamageCrElectric0;
    FName ADamageCrChestBack2;
    FName ADamageCrChestForward2;
    FName ADamageCrChestLeft2;
    FName ADamageCrChestRight2;
    FName ADamageCrArmRight2;
    FName ADamageCrArmLeft2;
    FName ADamageCrLegLeft2;
    FName ADamageCrLegRight2;
    FName ADamageCrElectric2;
    BYTE unk_844[0x878 - 0x844];
    FName AJumpForwardR;
    FName AJumpForwardL;
    FName AJumpStart;
    BYTE unk_884[0x8b4 - 0x884];
    FName ADeathStForward;
    FName ADeathStBack;
    FName ADeathStLeft;
    FName ADeathStRight;
    FName ADeathStDown;
    FName ADeathCrForward;
    FName ADeathCrBack;
    FName ADeathCrLeft;
    FName ADeathCrRight;
    FName ADeathCrDown;
    FName ADeathStForward2H;
    FName ADeathStBack2H;
    FName ADeathStLeft2H;
    FName ADeathStRight2H;
    FName ADeathStDown2H;
    FName ADeathCrForward2H;
    FName ADeathCrBack2H;
    FName ADeathCrLeft2H;
    FName ADeathCrRight2H;
    FName ADeathCrDown2H;
    BYTE unk_904[0x9e4 - 0x904];
    FName RightAnim;
    FName ForwardAnim;
    FName RunAnim;
    FName TurnAnim;
    FName CopyForwardAnim;
    FName CopyRightAnim;
    FName CopyRunAnim;
    FName LeftAnim;
    FLOAT RunningSpeed;
    BYTE unk_a08[4];
    FLOAT fWalkSpeedLimit;
    FLOAT fRunSpeedLimit;
    BYTE unk_a14[0xa44 - 0xa14];
    INT nJumpNumber;
    FLOAT fBlendTimeWithC0;
    INT ChannelForBlendWithC0;
    BYTE unk_a50[0xa6c - 0xa50];
    FLOAT ZipHeight;
    FLOAT Pipe4Height;
    BYTE unk_a74[0xa84 - 0xa74];
    class ASWeapon *MyWeapon;
    BYTE unk_a88[0xa9c - 0xa88];
    INT ClientSmoothFlags;
    BYTE unk_aa0[0xaa8 - 0xaa0];
    FLOAT iTeamSpying;
    FLOAT fTimeOfFeetLedge;
    BYTE unk_ab0[2];
    BYTE ZoneConfig;
    BYTE ZoneConfigForClient;
    BYTE WeaponLoaded;
    BYTE unk_ab5[0xad8 - 0xab5];
    BYTE PipHFire;
    BYTE BTW;
    BYTE unk_ada;
    BYTE SPawnType;
    BYTE unk_adc[0xaf0 - 0xadc];
    BITFIELD bReadyForShortLadder : 1;
    BITFIELD bReadyForHoistClimb : 1;
    BITFIELD bCanBeGrabbed : 1;
    BITFIELD bForceSpied : 1;
    BITFIELD bQuickGadgetHasBegun : 1;
    BITFIELD unk_af0_5 : 1;
    BITFIELD bStickyShocking : 1;
    BITFIELD unk_af0_7 : 3;
    BITFIELD bStickyShockedInTheHead : 1;
    BITFIELD unk_af0_11 : 3;
    BITFIELD bLyingOnGround : 1;
    BITFIELD bNoRunAnimation : 1;
    BITFIELD unk_af0_16 : 3;
    BITFIELD bIsRolling : 1;
    BITFIELD bIsZipSpeed : 1;
    BITFIELD bSleeping : 1;
    BITFIELD bIsPipe4Decal : 1;
    BITFIELD bIsLeftPart : 1;
    BITFIELD unk_af0_24 : 2;
    BITFIELD bBeginSpecial12Anim : 1;
    BITFIELD unk_af0_27 : 2;
    BITFIELD bWeaponTransit : 1;
    BITFIELD unk_af0_30 : 2;
    BITFIELD bSpyBulletOn : 1;
    BITFIELD bDetectedByHBS : 1;
    BYTE unk_af8[0xb60 - 0xaf8];

    virtual void Crouch(UBOOL bClientSimulation);
    void eventStartCrouch(FLOAT HeightAdjust);
    BYTE StartActionRootMotion(INT Action, FVector MoveAfter, FLOAT Yaw);
    INT CheckLedgeGrab(BYTE Mode);
    void ReinitBecauseOfDivergences();
    void execReinitBecauseOfDivergences(struct FFrame &Stack, void *const Result);
    void MyDoJump();
    void execMyDoJump(FFrame &Stack, void *const Result);
    void ExecuteAction(INT Action);
    void PlayDamageAnimation(INT Action);
    void eventPlayFirstPersonDamage(INT TheAction);
    void eventBeginStickySkin();
    void eventevStickyShockSfx(UBOOL bSpawn);
    BYTE UnZipSpeed(UBOOL bTest);
    BYTE SetColAfterPipe4(UBOOL bTest);
    void execCanUnZipSpeed(FFrame &Stack, void *const Result);
    void execCanSetColAfterPipe4(FFrame &Stack, void *const Result);
    void PlayWalkingAction(INT Action);
    void ResetLocomotionChannels();
    void ResetWalkingChannels();
    void PlayJumpAnimation(INT Action);
    void SetLedgeAnimations();
    void SetFenceAnimations();
    void SetHorizontalPipeAnimations();
    void SetProneHorizontalPipeAnimations();
    UBOOL CheckIfCanStartSHL(FVector &Location, FVector &Direction, FVector &ZipP1, FVector &ZipP2, UBOOL IgnorePawn);
    BYTE FindHoistClimbType(void *Ledge, FVector Start, FVector Direction, UBOOL IgnorePawn, UBOOL QuickCheckBarrier);
    void PlayRollAnimation();
    void PlayRollUpAnimation();
    void PlayAnimBlendingWithC0(INT Channel, FName Sequence, FLOAT BlendTime, FLOAT Rate);
    void eventNotifyQuickLaunch();
    void eventEvSetWeaponLoaded(INT num);
    void PlayDeathAnimation(INT Direction);
};

APlayerController *GetTopOwner(AActor *Actor);
extern const FVector &GMath_UnitZ;
extern UBOOL GScriptFunctionLookupEnabled; // Descriptive name for the gate read at 0x10c968f0.

struct FFieldHashEntry {
    UObject *Field;
    INT Next;
};

struct FFieldHash {
    INT HashCount;
    FFieldHashEntry *Entries;
};

class UField : public UObject {
public:
    virtual ~UField();
    virtual void AddCppProperty(UProperty *Property);
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT GetPropertiesSize();

    UField *SuperField;
    UField *Next;
};

class UStruct : public UField {
public:
    BYTE unk_30[0x68 - 0x30];
};

class UState : public UStruct {
public:
    BYTE unk_68[0x80 - 0x68];
    UState *GetSuperState() const { return (UState *)SuperField; }
    FFieldHash FieldHash;
};

class UClass : public UState {
public:
    DWORD ClassCastFlags;
    BYTE unk_8c[0xac - 0x8c];
    TArray<BYTE> Defaults;
    BYTE unk_b8[0x104 - 0xb8];
    void (*ClassConstructor)(void *);
    BYTE unk_108[0x114 - 0x108];
};

struct FStateFrame : public FFrame {
    BYTE unk_14[4];
    UState *StateNode;
    BYTE unk_1c[0x28 - 0x1c];
    INT LatentAction;
};

inline UBOOL UObject::IsInState(FName StateName) const
{
    for (UState *State = StateFrame ? StateFrame->StateNode : 0; State; State = State->GetSuperState())
        if (State->GetFName() == StateName)
            return 1;
    return 0;
}

#endif
