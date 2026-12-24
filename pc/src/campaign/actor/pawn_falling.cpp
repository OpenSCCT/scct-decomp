// pawn_falling.cpp -- APawn::physFalling: a pawn in the air
#include "../level/check_result.h"
#include "../level/level.h"
#include "../materials/material.h"
#include "../math/app_math.h"
#include "../object/class.h"
#include "controllers.h"
#include "level_infos.h"
#include "pawns.h"
#include "volumes.h"

FVector VRand();

// APawn::GetFallVelocity: the velocity after TimeTick under Accel, and with less speed to the sides on a multiplayer map.
// The name is invented.
FVector APawn::GetFallVelocity(FVector OldVelocity, FVector Accel, FLOAT TimeTick)
{
    if (Level->bMultiplayerMap) {
        FLOAT Drag = 1.0f - TimeTick * 0.5f;
        OldVelocity.X *= Drag;
        OldVelocity.Y *= Drag;
    }
    FVector NewVelocity = OldVelocity + Accel * TimeTick * 0.5f;
    return NewVelocity;
}

// APawn::physFalling: lets the pawn fall in pieces of at most a twentieth of a second. It can steer a little, lands on
// flat ground and slides along anything steeper.
void APawn::physFalling(FLOAT DeltaTime, INT Iterations)
{
    FLOAT BoundSpeed = 0.0f;
    FVector OldAcceleration = Acceleration;
    FCheckResult Hit(1.0f);
    FLOAT Control = AirControl;

    Acceleration.Z = 0.0f;
    if (Control > 0.05f) {
        // No steering into a wall.
        FVector TestWalk = (Control * AccelRate * Acceleration.SafeNormal() + Velocity) * DeltaTime;
        TestWalk.Z = 0.0f;
        GetLevel()->SingleLineCheck(Hit, this, Location + TestWalk, Location, 0x26, GetCylinderExtent());
        if (Hit.Actor) {
            Control = 0.0f;
        }
    }

    FLOAT MaxAccel = Control * AccelRate;
    FVector Velocity2D = Velocity;
    Velocity2D.Z = 0.0f;
    FLOAT Speed2D = Velocity2D.Size();
    if (Speed2D < 10.0f && Control > 0.0f) {
        MaxAccel += (10.0f - Speed2D) / DeltaTime;
    } else if (Speed2D >= GroundSpeed) {
        if (Control <= 0.05f) {
            MaxAccel = 1.0f;
        } else {
            BoundSpeed = Speed2D;
        }
    }
    if (Acceleration.SizeSquared() > MaxAccel * MaxAccel) {
        Acceleration = Acceleration.SafeNormal();
        Acceleration *= MaxAccel;
    }

    FLOAT RemainingTime = DeltaTime;
    FVector OldLocation;
    while (RemainingTime > 0.0f && Iterations < 8) {
        Iterations++;
        FLOAT TimeTick;
        if (RemainingTime > 0.05f) {
            TimeTick = Min(0.05f, RemainingTime * 0.5f);
        } else {
            TimeTick = RemainingTime;
        }
        RemainingTime -= TimeTick;
        OldLocation = Location;
        bJustTeleported = 0;
        FVector OldVelocity = Velocity;
        Velocity = GetFallVelocity(OldVelocity, Acceleration + PhysicsVolume->Gravity, TimeTick);
        if (BoundSpeed != 0.0f) {
            // Keep the speed to the sides that the fall began with.
            FVector Velocity2D = Velocity;
            Velocity2D.Z = 0.0f;
            if (Velocity2D.SizeSquared() > BoundSpeed * BoundSpeed) {
                Velocity2D = Velocity2D.SafeNormal();
                Velocity2D = Velocity2D * BoundSpeed;
                Velocity2D.Z = Velocity.Z;
                Velocity = Velocity2D;
            }
        }

        FVector Delta = (Velocity + PhysicsVolume->ZoneVelocity) * TimeTick;
        GetLevel()->MoveActor(this, Delta, Rotation, Hit);
        if (bDeleteMe) {
            return;
        }

        if (Hit.Time < 1.0f) {
            if (Hit.Time == 0.0f && Acceleration.SizeSquared() == 0.0f) {
                // Stuck in something: look for a place beside it, first near, then further away.
                FCheckResult StuckHit(1.0f);
                GetLevel()->SingleLineCheck(StuckHit, this, Location, Location, 0x1f, GetCylinderExtent());
                if (StuckHit.Time == 0.0f) {
                    INT i;
                    for (i = 0; i < 4; i++) {
                        FVector FreeLocation = Location + VRand() * 2.0f;
                        if (GetLevel()->SinglePointCheck(FreeLocation, GetCylinderExtent(),
                                                         bIsPlayerPawn ? 0x8000 : 0x10000, this, &Hit)) {
                            GetLevel()->FarMoveActor(this, FreeLocation, 0, 1);
                            return;
                        }
                    }
                    for (i = 0; i < 4; i++) {
                        FVector FreeLocation = Location + VRand() * 4.0f;
                        if (GetLevel()->SinglePointCheck(FreeLocation, GetCylinderExtent(),
                                                         bIsPlayerPawn ? 0x8000 : 0x10000, this, &Hit)) {
                            GetLevel()->FarMoveActor(this, FreeLocation, 0, 1);
                            return;
                        }
                    }
                }
            }

            if (Hit.Normal.Z >= 0.707f) {
                RemainingTime += TimeTick * (1.0f - Hit.Time);
                if (!bJustTeleported && Hit.Time > 0.1f && Hit.Time * TimeTick > 0.003f) {
                    Velocity = (Location - OldLocation) / (Hit.Time * TimeTick);
                }
                processLanded(Hit.Normal, Hit.Actor, RemainingTime, Iterations);
                if (Hit.Actor->bIsPlayerPawn) {
                    SetBase(Hit.Actor, Hit.Normal, 1);
                }
                return;
            } else {
                processHitWall(Hit.Normal, Hit.Actor);
                FVector OldHitNormal = Hit.Normal;
                FVector Slide = (Delta - Hit.Normal * (Delta | Hit.Normal)) * (1.0f - Hit.Time);
                if ((Slide | Delta) >= 0.0f) {
                    GetLevel()->MoveActor(this, Slide + OldHitNormal * 0.1f, Rotation, Hit);
                    if (Hit.Time < 1.0f) {
                        if (Hit.Normal.Z >= 0.707f) {
                            processLanded(Hit.Normal, Hit.Actor, 0.0f, Iterations);
                            return;
                        }
                        processHitWall(Hit.Normal, Hit.Actor);
                        if (Hit.Actor->bIsPawn) {
                            // Push the pawn below away.
                            FCheckResult PushHit(1.0f);
                            FVector Away = -Hit.Normal;
                            Away.Z = 0.0f;
                            GetLevel()->MoveActor(Hit.Actor, Away.SafeNormal() + FVector(0, 0, 1), Hit.Actor->Rotation,
                                                  PushHit);
                        }
                        FVector DesiredDir = Delta.SafeNormal();
                        SlideAlongWalls(DesiredDir, Slide, Hit.Normal, OldHitNormal, Hit.Time);
                        // Between two slopes that face each other.
                        UBOOL bDitch = OldHitNormal.Z > 0.0f && Hit.Normal.Z > 0.0f && Slide.Z == 0.0f
                            && (Hit.Normal | OldHitNormal) < 0.0f;
                        GetLevel()->MoveActor(this, Slide, Rotation, Hit);
                        if (bDitch || Hit.Normal.Z >= 0.707f) {
                            processLanded(Hit.Normal, Hit.Actor, 0.0f, Iterations);
                            return;
                        }
                    }
                }
                FLOAT OldVelocityZ = OldVelocity.Z;
                OldVelocity = (Location - OldLocation) / TimeTick;
                OldVelocity.Z = OldVelocityZ;
            }
        }

        if (!bJustTeleported) {
            Velocity = (Location - OldLocation) / TimeTick - PhysicsVolume->ZoneVelocity;
            if (Velocity.Z < OldVelocity.Z || OldVelocity.Z >= 0.0f) {
                Velocity = 2.0f * Velocity - OldVelocity;
            }
            if (Velocity.SizeSquared() > PhysicsVolume->TerminalVelocity * PhysicsVolume->TerminalVelocity) {
                Velocity = Velocity.SafeNormal();
                Velocity *= PhysicsVolume->TerminalVelocity;
            }
        }
    }
    Acceleration = OldAcceleration;
}
