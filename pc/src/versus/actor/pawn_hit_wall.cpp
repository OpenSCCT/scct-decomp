// pawn_hit_wall.cpp -- APawn::processHitWall: tells the script about a wall the pawn ran into
#include "actor_physics_layout.h"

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
