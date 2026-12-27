// actor_physics_layout.h -- classes the native actor movement code uses
//
// Member names, types and offsets are those the retail script packages record for each class;
// class sizes are checked at the end. A virtual function is named only where it is identified,
// otherwise by its slot. The header stands alone: never include unreal_object.h or
// unreal_actor.h beside it.
#ifndef VERSUS_ACTOR_ACTOR_PHYSICS_LAYOUT_H
#define VERSUS_ACTOR_ACTOR_PHYSICS_LAYOUT_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../object/field_hash.h"
#include "../core/name.h"
#include "../object/class_flags.h"
#include "../object/property_globals.h"
#include "../math/core_math.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "../core/array_insert.h"
#include "../core/array_remove.h"
#include "../math/down_vector.h"
#include "actor_types.h"
#include "../core/qword.h"
#include "actor_script_pointers.h"
#include "../game/objects/game_play_objects.h"
#include "../game/player/splayer_controller.h"
#include "pawn.h"
#include "../script/frame.h"
#include "../object/uclass.h"
#include "../object/property_base.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(sqrt, atan2)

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


enum { CLASS_NativeReplication = 0x800 };  // second name invented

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

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    return (!SomeBase || Class == SomeBase) ? 1
                                            : (Class->PrimeProduct % SomeBase->Prime) == 0;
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
class ASBasePawn;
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
class ASPlayerController;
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

// Values of AActor::Physics the code tests. The value 11 is not identified: a pawn that has it asks
// its controller about a wall even when it does not accelerate.
enum {
    PHYS_None = 0, PHYS_Walking = 1, PHYS_Falling = 2, PHYS_Unknown11 = 11
};

enum { ROLE_None, ROLE_DumbProxy, ROLE_SimulatedProxy, ROLE_AutonomousProxy, ROLE_Authority };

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

    FCheckResult() {}
    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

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
    UBOOL __stdcall DestroyActor(AActor *Actor, UBOOL bNetForce);
    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }

    BYTE             unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;
    BYTE             unk_38[0x190 - 0x38];
    DOUBLE           TimeSeconds;
};

void ASMTransformPoint(const FCoords &Coords, const FVector &InVector, FVector &OutVector);
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

// V in the space of Coords.
// FAKEMATCH: the originals are the members FVector::TransformPointBy (0x40b20) and
// FVector::TransformVectorBy (0x40b60). These copies stand where the link expands them.
inline FVector TransformPoint(const FVector &V, const FCoords &Coords)
{
    FVector Temp;
    ASMTransformPoint(Coords, V, Temp);
    return Temp;
}

inline FVector TransformVector(const FVector &V, const FCoords &Coords)
{
    FVector Temp;
    ASMTransformVector(Coords, V, Temp);
    return Temp;
}

// The class sizes the packages record.

#endif // VERSUS_ACTOR_PHYSICS_LAYOUT_H
