// Work item 0324: Versus RVA 0x8f8f0-0x8fb9b.
// AActor vtable slots 36 and 37 and three overrides. The slot names are not
// recovered, so they are called PostNetReceive/37; the argument record is
// FActorStateRecord.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../game/pawn/spawns.h"
#include "mover.h"
#include "actor_state_record.h"

// Out-of-line vector compare at 0x92e40. Its object was built with /GL, so
// LTCG passes A in EDX and B in ECX.
#pragma auto_inline(off)
UBOOL VectorsDiffer_92e40(const FVector &A, const FVector &B)
{
    return A.X != B.X || A.Y != B.Y || A.Z != B.Z;
}
#pragma auto_inline(on)

class UFunction;

class ULevel {
public:
    // 0x11b4b0
    UBOOL Unnamed_11b4b0(AActor *Actor, const FVector &Destination, UBOOL A, UBOOL B, UBOOL C);
};


// RVA 0x8f8f0
void AActor::MoveTo(const FVector &NewLocation)
{
    XLevel->Unnamed_11b4b0(this, NewLocation, 0, 1, 1);
}

// APawn::eventSetAnimAction
inline void APawn::eventSetAnimAction(FName NewAction)
{
    struct FParms { FName NewAction; } Parms;
    Parms.NewAction = NewAction;
    ProcessEvent(FindFunctionChecked(NAME_SetAnimAction), &Parms);
}

// RVA 0x8f910
void APawn::PostNetReceive(FActorStateRecord *R)
{
    if (Role != 2) {
        if (R->PawnPosition.Location != PawnPosition.Location || R->PawnPosition.Rotation != PawnPosition.Rotation
            || VectorsDiffer_92e40(R->PawnPosition.Velocity, PawnPosition.Velocity)) {
            if (Physics != 12) {
                if (Physics != 5 || bUseRootMotionAdditionnalPhysics) {
                    Location = PawnPosition.Location;
                    Rotation = PawnPosition.Rotation;
                }
                Velocity = PawnPosition.Velocity;
            }
        }
    }
    AActor::PostNetReceive(R);
    if (R->AnimAction != AnimAction && AnimAction != NAME_None)
        eventSetAnimAction(AnimAction);
}

// RVA 0x8fa40
void APawn::MoveTo(const FVector &NewLocation)
{
    if (Role == 2) {
        if (Velocity.X == 0.f && Velocity.Y == 0.f && Velocity.Z == 0.f)
            bSimGravityDisabled = 1;
        else
            bSimGravityDisabled = 0;
        return;
    }
    AActor::MoveTo(NewLocation);
}

// RVA 0x8fac0
void AMover::PostNetReceive(FActorStateRecord *R)
{
    AActor::PostNetReceive(R);
    if (R->SimInterpolate != SimInterpolate) {
        OldPos = SimOldPos;
        PhysAlpha = SimInterpolate.X * 0.01f;
        PhysRate = SimInterpolate.Y * 0.01f;
        OldRot = Rotation;
        INT Packed = (INT)SimInterpolate.Z;
        KeyNum = (BYTE)Packed;
        PrevKeyNum = (BYTE)(Packed >> 8);
        setPhysics(15, 0, GMath_UnitZ);
        bInterpolating = 1;
    }
}

// Scaffolding for the LTCG link of 0x8f910, not part of the unit.
void Escape(void *);
#pragma inline_depth(0)
void Keep_PostNetReceive(APawn *Object, FActorStateRecord *Old)
{
    Object->APawn::PostNetReceive(Old);
}
#pragma inline_depth()

void Driver_8f910(APawn *A, FActorStateRecord *R)
{
    // Retail reaches it through vtables, so its address is taken.
    typedef void (APawn::*Slot36Fn)(FActorStateRecord *);
    Escape((void *)&Keep_PostNetReceive);
    Slot36Fn Fn = &APawn::PostNetReceive;
    Escape(&Fn);
    (A->*Fn)(R);
}
