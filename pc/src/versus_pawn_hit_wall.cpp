// versus_pawn_hit_wall.cpp -- APawn::processHitWall (0x12ced0): lets the pawn's controller and script
// react to a wall, unless the pawn can get past it by crouching.
#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#include "versus_actor_physics_layout.h"

#define MAXSTEPHEIGHT 34.f      // the script constant Engine.Actor.MAXSTEPHEIGHT

// APawn::processHitWall, 0x12ced0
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
void Driver_12ced0(APawn *Pawn, FVector &HitNormal, AActor *Wall)
{
    Pawn->APawn::processHitWall(HitNormal, Wall);
    Pawn->APawn::processHitWall(HitNormal, Wall);
}
