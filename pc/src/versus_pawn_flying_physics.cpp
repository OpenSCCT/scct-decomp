// versus_pawn_flying_physics.cpp -- APawn::physFlying (0x12e960): moves a flying pawn, sliding it
// along or lifting it over what it meets.
#include "versus_actor_physics_inlines.h"

// APawn::physFlying, 0x12e960
void APawn::physFlying(FLOAT DeltaTime, INT Iterations)
{
    if (bCollideWorld && Region.ZoneNumber == 0 && !bIgnoreOutOfWorld) {
        // outside the world
        if (!Controller || !Controller->bIsPlayer)
            GetLevel()->DestroyActor(this, 0);
        return;
    }

    FVector AccelDir;
    if (Acceleration.IsZero())
        AccelDir = Acceleration;
    else
        AccelDir = Acceleration.SafeNormal();
    calcVelocity(AccelDir, DeltaTime, AirSpeed, 0.f, 1, 0);

    FVector OldLocation = Location;
    bJustTeleported = 0;
    FVector ZoneVelocity;
    ZoneVelocity = GMath_Zero;
    FVector Delta = (Velocity + ZoneVelocity) * DeltaTime;
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    if (Hit.Time < 1.f) {
        Floor = Hit.Normal;
        FVector GravDir = GDownVector;
        FVector DesiredDir = Delta.SafeNormal();
        FVector VelDir = Velocity.SafeNormal();
        FLOAT UpDown = GravDir | VelDir;
        if (Abs(Hit.Normal.Z) < 0.2f && UpDown < 0.5f && UpDown > -0.2f) {
            FLOAT StepZ = Location.Z;
            stepUp(GravDir, DesiredDir, Delta * (1.f - Hit.Time), Hit);
            OldLocation.Z = Location.Z + (OldLocation.Z - StepZ);
        } else {
            processHitWall(Hit.Normal, Hit.Actor);
            FVector OldHitNormal = Hit.Normal;
            FVector Slide = (Delta - Hit.Normal * (Delta | Hit.Normal)) * (1.f - Hit.Time);
            if ((Slide | Delta) >= 0.f) {
                GetLevel()->MoveActor(this, Slide, Rotation, Hit);
                if (Hit.Time < 1.f) {
                    processHitWall(Hit.Normal, Hit.Actor);
                    TwoWallAdjust(DesiredDir, Slide, Hit.Normal, OldHitNormal, Hit.Time);
                    GetLevel()->MoveActor(this, Slide, Rotation, Hit);
                }
            }
        }
    } else {
        Floor = GMath_UnitZ;
    }

    if (!bJustTeleported && !bNoVelocityUpdate)
        Velocity = (Location - OldLocation) / DeltaTime;
    bNoVelocityUpdate = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_12e960(APawn *Pawn, FLOAT DeltaTime)
{
    Pawn->physFlying(DeltaTime, 0);
    Pawn->physFlying(DeltaTime, 1);
}
