// w4_item_0045.cpp -- Versus work item 0045: AActor::processLanded (RVA 0x12d200).
// Names follow Unreal Engine 2 AActor / ULevel / FCheckResult conventions
// (bDeleteMe, bOrientOnSlope, Physics, Velocity, Rotation, XLevel, setPhysics,
// FindSlopeRotation, eventLanded, MoveActor).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "actor.h"

enum EPhysics {
    PHYS_None    = 0,
    PHYS_Walking = 1,
    PHYS_Falling = 2
};

class UFunction;
class UPrimitive;
class UMaterial;

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;
    UPrimitive *Primitive;
    FLOAT Time;
    INT Item;
    UMaterial *Material;
    DWORD unk_30;
    DWORD unk_34;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

class ULevel {
public:
    UBOOL MoveActor(
        AActor *Actor,
        const FVector &Delta,
        const FRotator &NewRotation,
        FCheckResult &Hit,
        UBOOL bTest = 0,
        UBOOL bIgnorePawns = 0,
        UBOOL bIgnoreBases = 0,
        UBOOL bNoFail = 0,
        UBOOL bExtra = 0
    );
};

extern FName ENGINE_Landed;

struct AActor_eventLanded_Parms {
    FVector HitNormal;
};

// AActor::eventLanded -- dispatches the UnrealScript Landed event (0x12f560, out-of-line in retail).
__declspec(noinline) void AActor::eventLanded(FVector HitNormal)
{
    AActor_eventLanded_Parms Parms;
    Parms.HitNormal = HitNormal;
    ProcessEvent(FindFunctionChecked(ENGINE_Landed), &Parms);
}

// AActor::processLanded -- handles an actor landing from a fall and optional slope alignment.
void AActor::processLanded(
    const FVector &HitNormal,
    AActor *HitActor,
    FLOAT remainingTime,
    INT Iterations)
{
    if (bDeleteMe)
        return;

    eventLanded(HitNormal);

    if (Physics == PHYS_Falling) {
        setPhysics(PHYS_None, HitActor, HitNormal);
        Velocity = GMath_Zero;
    }

    if (bOrientOnSlope && Physics == PHYS_None) {
        FCheckResult Hit(1.0f);
        FRotator NewRotation = FindSlopeRotation(HitNormal, Rotation);
        XLevel->MoveActor(this, GMath_Zero, NewRotation, Hit);
    }
}

// Scaffolding for the LTCG link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Ptr) { return Ptr; }

#pragma inline_depth(0)
void Keep_processLanded(AActor *Object, const FVector &HitNormal, AActor *HitActor, FLOAT RemainingTime, INT Iterations)
{
    Object->AActor::processLanded(HitNormal, HitActor, RemainingTime, Iterations);
}
#pragma inline_depth()

void Driver_12d200(
    void *Mem,
    AActor *Other,
    const FVector &HitNormal,
    AActor *HitActor,
    FLOAT remainingTime,
    INT Iterations)
{
    Escape((void *)&GMath_Zero);
    Escape((void *)&Keep_processLanded);
    AActor *A = (AActor *)Mem;
    A->processLanded(HitNormal, HitActor, remainingTime, Iterations);
    Other->eventLanded(HitNormal);
}
