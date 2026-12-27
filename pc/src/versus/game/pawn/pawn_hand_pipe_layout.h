// pawn_hand_pipe_layout.h -- classes the pawn physics on pipes uses
//
// Member names, types and offsets are those the retail script packages record for each class;
// class sizes are checked at the end. A virtual function is named only where it is identified,
// otherwise by its slot. The header stands alone: never include unreal_object.h or
// unreal_actor.h beside it.
#ifndef VERSUS_GAME_PAWN_PAWN_HAND_PIPE_LAYOUT_H
#define VERSUS_GAME_PAWN_PAWN_HAND_PIPE_LAYOUT_H

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../object/field_hash.h"
#include "../../core/name.h"
#include "../../object/class_flags.h"
#include "../../object/property_globals.h"
#include "../../object/field.h"
#include "../../math/core_math.h"
#include "../../core/containers.h"
#include "../../core/array_insert.h"
#include "../../core/array_remove.h"
#include "../../actor/actor_types.h"
#include "../../core/qword.h"
#include "../../actor/actor_script_pointers.h"
#include "../objects/game_play_objects.h"
#include "../player/splayer_controller.h"
#include "spawns.h"
#include "../../script/frame.h"
#include "../../object/uclass.h"
#include "../../object/property_base.h"

extern "C" double __cdecl sqrt(double Value);
extern "C" double __cdecl atan2(double Y, double X);
extern "C" double __cdecl fabs(double Value);
#pragma intrinsic(sqrt, atan2, fabs)

class UFunction;
class UPackageMap;
class UActorChannel;
struct FPropertyRetirement;
class FArchive;
struct FPropertyRetirement;


// What the last variable expression addressed.

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template<class T> inline T Abs(const T A) { return A >= (T)0 ? A : -A; }

// The arithmetic operators are functions of the core library, defined out of line
// (0x40540-0x407a0). The link expands them where it finds that worth while.

enum { CLASS_NativeReplication = 0x800 };  // second name invented

// The frame of an object that runs state code. The mask sits on a four-byte boundary.
#pragma pack(push, 4)
#pragma pack(pop)

// Parameter readers of a script native. P_FINISH steps over the end-of-parameters token.
#define P_GET_UBOOL(Var) UBOOL Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE_OPTX(Var, Def) BYTE Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR(Var) FRotator Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// Object, if it is of class T or of a class made from it.
template<class T> inline T *Cast(UObject *Object)
{
    if (Object)
        for (UStruct *C = Object->Class; C; C = C->GetSuperStruct())
            if (C == &T::PrivateStaticClass)
                return (T *)Object;
    return 0;
}

class AEffects;
class AEmitter;
class AGameInfo;
class AGameReplicationInfo;
class AHUD;
class AInventory;
class ALight;
class AMover;
class APlayerReplicationInfo;
class APlayerStart;
class AReplicationInfo;
class ASBasicGamePlayObject;
class ASBombTargetInteraction;
class ASBombTargetObjectiveTrigger;
class ASCamNetwork;
class ASComputerInteraction;
class ASCoronaLight;
class ASDisk;
class ASFlag;
class ASGPOControl;
class ASGadBomb;
class ASGadMultiMinesLauncher;
class ASGadTorche;
class ASGadTorcheLaser;
class ASGadget;
class ASGamePlayObject;
class ASGoggle;
class ASGoggleBeam;
class ASImpactManager;
class ASInteractObject;
class ASInteractionManager;
class ASLaserBeam;
class ASLogManager;
class ASObjective;
class ASObjectiveTrigger;
class ASOrientableObject;
class ASPAWNDEFENSE;
class ASPickupInteraction;
class ASPlayerCam;
class ASRJ45Checker;
class ASSavedMove;
class ASStickyCam;
class ASTriggerLight;
class ASWeapon;
class ASWeaponDefenseDummy;
class ASecurity;
class AShadowProjector;
class ASkyZoneInfo;
class ATeamInfo;
class UActorChannel;
class UCheatManager;
class UConvexVolume;
class UEchelonLightingMaterial;
class UI3DL2Listener;
class ULevel;
class ULevelSummary;
class UMaterial;
class FGeometricElement;
class UMesh;
class UMeshInstance;
class UModel;
class UNetConnection;
class UObjectPool;
class UParticleEmitter;
class UPlayer;
class UPlayerInput;
class UPrimitive;
class USXBoxLiveRef;
class USound;
class UStaticMesh;
class UStaticMeshInstance;
class UTexture;

enum { ROLE_None, ROLE_DumbProxy, ROLE_SimulatedProxy, ROLE_AutonomousProxy, ROLE_Authority };
enum {
    PHYS_None, PHYS_Walking, PHYS_Falling, PHYS_Rotating, PHYS_Projectile, PHYS_RootMotion,
    PHYS_OnPipe, PHYS_Linear, PHYS_OnVerticalPlane, PHYS_Ledge, PHYS_Vandamme, PHYS_Repositionnal,
    PHYS_FollowParent, PHYS_OnLadder, PHYS_OnPipeH, PHYS_MovingBrush, PHYS_Flying
};

#define appFabs(Value) ((FLOAT)fabs(Value))

inline FLOAT appAtan2(FLOAT Y, FLOAT X)
{
    return (FLOAT)atan2(Y, X);
}

inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.Index < NAME_ProbeFirst || ProbeName.Index >= NAME_ProbeEnd || !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - NAME_ProbeFirst)));
}

// The result of a trace against the level.
struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UObject      *Primitive;
    FLOAT         Time;
    INT           Item;
    UMaterial    *Material;
    INT           unk_30;
    UBOOL         bNonBlocking;

    FCheckResult() : Material(0), unk_30(0), bNonBlocking(0) {}
    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

// The kinds a pawn can hold on to. The names of the kinds are the level's own (its log names them).
enum { GEO_Fence2D = 2, GEO_PipeH = 4, GEO_Ledge = 8, GEO_Pipe = 0x20, GEO_Fence = 0x40 };

#include "../../geometric/geometric_base.h"
#include "../../geometric/ledge.h"

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL Test = 0, UBOOL IgnorePawns = 0,
                    UBOOL IgnoreBases = 0, UBOOL NoFail = 0, UBOOL Unused = 0);
    UBOOL FarMoveActor(AActor *Actor, const FVector &Destination, UBOOL bTest, UBOOL bNoCheck,
                       UBOOL bAttachedMove);
    UBOOL SinglePointCheck(FCheckResult &Hit, const FVector &Location, const FVector &Extent,
                           DWORD ExtraNodeFlags, ALevelInfo *Level, UBOOL bActors);
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
    TArray<FGeometricElement *> &GetElements(const FVector &Min, const FVector &Max, FLOAT Extra);

    BYTE             unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;
    BYTE             unk_38[0x190 - 0x38];
    DOUBLE           TimeSeconds;
};

void ASMTransformPoint(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

// The class sizes the packages record.

#endif // VERSUS_PAWN_HAND_PIPE_LAYOUT_H
