// pawn_hit_wall.cpp -- APawn::processHitWall: tells the script about a wall the pawn ran into

#include "actor_physics_layout.h"
#include "../math/core_math.h"

#define MAXSTEPHEIGHT 34.f      // the script constant Engine.Actor.MAXSTEPHEIGHT

// APawn::processHitWall
void APawn::processHitWall(FVector &HitNormal, AActor *HitActor)
{
    if (!HitActor || HitActor->IsA(APawn::StaticClass()))
        return;

    if (!bDirectHitWall && Controller) {
        if (Physics == PHYS_Unknown11 && Controller->eventNotifyHitWall(HitNormal, HitActor))
            return;
        if (Acceleration.IsZero() && Physics != PHYS_Unknown11)
            return;

        FVector Dir = Velocity.SafeNormal();
        if (Physics == PHYS_Walking) {
            HitNormal.Z = 0.f;
            Dir.Z = 0.f;
            HitNormal = HitNormal.SafeNormal();
            Dir = Dir.SafeNormal();
        }
        if (Controller->MinHitWall < (Dir | HitNormal))
            return;
        if (Controller->eventNotifyHitWall(HitNormal, HitActor))
            return;

        if (Physics != PHYS_Falling) {
            UBOOL bTryCrouch = Physics == PHYS_Walking && bCanCrouch && !bIsCrouched
                               && !IsHumanControlled();
            if (bTryCrouch && CanCrouchWalk(Location, Location + CollisionRadius * Dir))
                return;
            FCheckResult Hit(1.f);
            GetLevel()->MoveActor(this, FVector(0.f, 0.f, -MAXSTEPHEIGHT), Rotation, Hit);
            if (bTryCrouch && CanCrouchWalk(Location, Location + CollisionRadius * Dir))
                return;
        }
    }
    eventHitWall(HitNormal, HitActor);
}

// Scaffolding for the link, not part of the unit.
void Driver_APawn_processHitWall(APawn *Pawn, FVector &HitNormal, AActor *Wall)
{
    Pawn->APawn::processHitWall(HitNormal, Wall);
    Pawn->APawn::processHitWall(HitNormal, Wall);
}

// The link reads the functions below as context. Other sources record them.

// FAKEMATCH: the original is FVector::operator+ (0x405a0), which the link expands here while the
// callers of CanCrouchWalk call the ordinary copy. The helper and its name are invented.
inline FVector Offset(const FVector &A, const FVector &B)
{
    return FVector(A.X + B.X, A.Y + B.Y, A.Z + B.Z);
}

// 0x12cdd0
__declspec(noinline) UBOOL APawn::CanCrouchWalk(const FVector &StartLocation,
                                                const FVector &EndLocation)
{
    const FVector HeightOffset(0.f, 0.f, CrouchHeight - CollisionHeight);
    const FVector Start = Offset(StartLocation, HeightOffset);
    const FVector End = Offset(EndLocation, HeightOffset);
    if (!bCanCrouch)
        return 0;

    FCheckResult Hit(1.f);
    GetLevel()->SingleLineCheck(Hit, this, End, Start, 0x286, GMath_Zero);
    if (Hit.Actor)
        return 0;
    GetLevel()->SingleLineCheck(Hit, this, End, Start, 0x86,
                                FVector(CrouchRadius, CrouchRadius, CrouchHeight));
    if (Hit.Time == 1.f) {
        bWantsToCrouch = 1;
        bTryToUncrouch = 1;
        UncrouchTime = 0.5f;
        return 1;
    }
    return 0;
}

// It matches in its own unit. Here the link sees that it keeps no address it is given.
// math/vector_scale_users.cpp holds it to the ordinary convention.


// Compiled without /GL, so the link keeps the operator on the ordinary convention as retail does.

void UseVectorScale(FVector &Result, const FVector &A, FLOAT Scale)
{
    Result = Scale * A;
}
