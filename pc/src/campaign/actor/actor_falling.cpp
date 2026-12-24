// actor_falling.cpp -- AActor::physFalling: how an actor falls
#include "../level/check_result.h"
#include "../level/level.h"
#include "../materials/material.h"
#include "../mesh/static_mesh.h"
#include "../object/class.h"
#include "controllers.h"
#include "level_infos.h"
#include "pawns.h"
#include "volumes.h"

// AActor::physFalling: lets the actor fall in pieces of at most a twentieth of a second. It bounces, lands, or slides
// along what it hits.
void AActor::physFalling(FLOAT DeltaTime, INT Iterations)
{
    if (Region.ZoneNumber == 0) {
        eventFellOutOfWorld();
        return;
    }

    FVector OldAcceleration = Acceleration;
    FLOAT RemainingTime = DeltaTime;
    FCheckResult Hit(1.0f);
    INT NumBounces = 0;
    while (RemainingTime > 0.0f && Iterations < 8) {
        Iterations++;
        FLOAT TimeTick;
        if (RemainingTime > 0.05f) {
            TimeTick = Min(0.05f, RemainingTime * 0.5f);
        } else {
            TimeTick = RemainingTime;
        }
        RemainingTime -= TimeTick;
        FVector OldLocation = Location;
        bJustTeleported = 0;
        FVector OldVelocity = Velocity;
        FLOAT Friction = 0.0f;
        Velocity = OldVelocity * (1.0f - Friction * TimeTick)
            + (Acceleration + PhysicsVolume->Gravity) * 0.5f * TimeTick;
        FVector Delta = (Velocity + PhysicsVolume->ZoneVelocity) * TimeTick;
        GetLevel()->MoveActor(this, Delta, Rotation, Hit);
        if (bDeleteMe) {
            return;
        }

        if (Hit.Time == 0.0f && bIsGamePlayObject && Hit.Primitive && Hit.Primitive->IsA(UStaticMesh::StaticClass())) {
            // It lies in a static mesh: on through it when there is room, out of it otherwise.
            if (FastPointCheck(Location + Delta, GetCylinderExtent(), 3, 0)) {
                GetLevel()->FarMoveActor(this, Location + Delta, 0, 1);
            } else {
                FVector HitNormal = Hit.Normal;
                HitNormal.Z = Max(HitNormal.Z, 0.71f);
                processHitWall(HitNormal, Hit.Actor);
            }
        } else if (Hit.Time < 1.0f) {
            if (bBounce) {
                processHitWall(Hit.Normal, Hit.Actor);
                if (Physics == PHYS_None) {
                    return;
                }
                if (NumBounces < 2) {
                    RemainingTime += TimeTick * (1.0f - Hit.Time);
                }
                NumBounces++;
            } else if (Hit.Normal.Z >= 0.707f) {
                RemainingTime += TimeTick * (1.0f - Hit.Time);
                if (!bJustTeleported && Hit.Time > 0.1f && Hit.Time * TimeTick > 0.003f) {
                    Velocity = (Location - OldLocation) / (Hit.Time * TimeTick);
                }
                processLanded(Hit.Normal, Hit.Actor, RemainingTime, Iterations);
                return;
            } else {
                processHitWall(Hit.Normal, Hit.Actor);
                FVector OldHitNormal = Hit.Normal;
                FVector Slide = (Delta - Hit.Normal * (Delta | Hit.Normal)) * (1.0f - Hit.Time);
                if ((Slide | Delta) >= 0.0f) {
                    if (Slide.Z > 0.0f) {
                        Slide *= 0.5f;
                    }
                    GetLevel()->MoveActor(this, Slide, Rotation, Hit);
                    if (Hit.Time < 1.0f) {
                        if (Hit.Normal.Z >= 0.707f) {
                            processLanded(Hit.Normal, Hit.Actor, 0.0f, Iterations);
                            return;
                        }
                        processHitWall(Hit.Normal, Hit.Actor);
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

        if (!bBounce && !bJustTeleported) {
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
