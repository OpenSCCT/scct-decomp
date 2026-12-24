// pawn_flying.cpp -- APawn::physFlying: how a pawn flies
#include "../level/check_result.h"
#include "../level/level.h"
#include "../materials/material.h"
#include "../mesh/static_mesh.h"
#include "../object/class.h"
#include "controllers.h"
#include "level_infos.h"
#include "pawns.h"
#include "volumes.h"

// APawn::physFlying: moves the pawn by its speed and that of the volume it is in. It steps up or slides along what it
// hits. The name is that of Versus.
void APawn::physFlying(FLOAT DeltaTime, INT Iterations)
{
    if (bCollides && Region.ZoneNumber == 0) {
        if (!Controller || !Controller->bIsPlayer) {
            GetLevel()->DestroyActor(this);
        }
        return;
    }

    FVector AccelDir;
    if (Acceleration.IsZero()) {
        AccelDir = Acceleration;
    } else {
        AccelDir = Acceleration.SafeNormal();
    }
    calcVelocity(AccelDir, DeltaTime, AirSpeed, 0.5f * PhysicsVolume->FluidFriction, 1, 0, 0);

    FVector OldLocation = Location;
    bJustTeleported = 0;
    FVector ZoneVelocity;
    if (IsPlayerPawn() || PhysicsVolume->ZoneVelocity.SizeSquared() > 90000.0f) {
        ZoneVelocity = PhysicsVolume->ZoneVelocity;
    } else {
        ZoneVelocity = GDefaultVector;
    }
    FVector Delta = (Velocity + ZoneVelocity) * DeltaTime;
    FCheckResult Hit(1.0f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    if (Hit.Time < 1.0f) {
        Floor = Hit.Normal;
        FVector GravDir(0, 0, -1);
        if (PhysicsVolume->Gravity.Z > 0.0f) {
            GravDir.Z = 1.0f;
        }
        FVector DesiredDir = Delta.SafeNormal();
        FVector VelocityDir = Velocity.SafeNormal();
        FLOAT UpDown = GravDir | VelocityDir;
        if (Abs(Hit.Normal.Z) < 0.2f && UpDown < 0.5f && UpDown > -0.2f) {
            FLOAT StepZ = Location.Z;
            StepUp(GravDir, DesiredDir, Delta * (1.0f - Hit.Time), Hit);
            OldLocation.Z = Location.Z + (OldLocation.Z - StepZ);
        } else {
            processHitWall(Hit.Normal, Hit.Actor);
            FVector OldHitNormal = Hit.Normal;
            FVector Slide = (Delta - Hit.Normal * (Delta | Hit.Normal)) * (1.0f - Hit.Time);
            if ((Slide | Delta) >= 0.0f) {
                GetLevel()->MoveActor(this, Slide, Rotation, Hit);
                if (Hit.Time < 1.0f) {
                    processHitWall(Hit.Normal, Hit.Actor);
                    SlideAlongWalls(DesiredDir, Slide, Hit.Normal, OldHitNormal, Hit.Time);
                    GetLevel()->MoveActor(this, Slide, Rotation, Hit);
                }
            }
        }
    } else {
        Floor = FVector(0, 0, 1);
    }

    if (!bJustTeleported) {
        Velocity = (Location - OldLocation) / DeltaTime;
    }
}
