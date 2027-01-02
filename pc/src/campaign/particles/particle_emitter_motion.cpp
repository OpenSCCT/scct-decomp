// particle_emitter_motion.cpp -- moving the particles of an emitter from one frame to the next
#include <math.h>
#include "particle_motion_views.h"
#include "particle_emitter.h"
#include "../actor/actor.h"
#include "../core/compiled_out_check.h"
#include "../level/level.h"
#include "../materials/material.h"

// The point where a line meets a plane. The name is not proved.
FVector FLinePlaneIntersection(const FVector &Point1, const FVector &Point2,
                               const FPlane &Plane);        // 0x6f580

// Sgn: the sign of Value, 1, -1 or 0. The name is not proved.
inline FLOAT Sgn(FLOAT Value)                               // 0x11c420
{
    return Value > 0.f ? 1 : Value < 0.f ? -1 : 0;
}

// Lerp: the value between A and B at Alpha, for floats at 0x11c0d0 and for bytes at 0x11c0f0. The
// name is not proved.
template<class T> inline T Lerp(const T &A, const T &B, FLOAT Alpha)
{
    return (T)(A + Alpha * (B - A));
}

// StepAlpha: how far Phase lies between two steps of a scale. A second step at time 0 counts as
// reached. The name is invented.
inline FLOAT StepAlpha(FLOAT Phase, FLOAT Time1, FLOAT Time2)
{
    if (Time2 != 0.f)
        return (Phase - Time1) / (Time2 - Time1);
    return 1.f;
}

// UParticleEmitter::UpdateParticles, vtable slot 31: spawns the particles that are due, moves the
// live ones, bounces them off the level or the collision planes and gives each its size and color
// for its age. Returns the number of live particles. The name of the function is not proved.
INT UParticleEmitter::UpdateParticles(FLOAT DeltaTime)
{
    BoundingBox.Init();
    INT DeadParticles = 0;
    if (Owner) {
        if (AddLocationFromOtherEmitter >= 0)
            AddLocationFromOtherEmitter =
                Clamp(AddLocationFromOtherEmitter, 0, Owner->Emitters.Num() - 1);
        if (AddVelocityFromOtherEmitter >= 0)
            AddVelocityFromOtherEmitter =
                Clamp(AddVelocityFromOtherEmitter, 0, Owner->Emitters.Num() - 1);
        if (SpawnFromOtherEmitter >= 0)
            SpawnFromOtherEmitter = Clamp(SpawnFromOtherEmitter, 0, Owner->Emitters.Num() - 1);

        FLOAT Rate;
        if (ActiveParticles < MaxActiveParticles) {
            if (AutomaticInitialSpawning)
                Rate = MaxActiveParticles / LifetimeRange.GetCenter();
            else
                Rate = InitialParticlesPerSecond;
        } else {
            Rate = ParticlesPerSecond;
        }
        if (Rate > 0.f && !KillPending)
            PPSFraction = SpawnParticles(PPSFraction, Rate, DeltaTime);

        for (INT Index = 0; Index < Min(MaxActiveParticles, ActiveParticles); Index++) {
            FParticle &Particle = Particles(Index);
            if (!(Particle.Flags & PARTICLE_Active)) {
                DeadParticles++;
                continue;
            }

            // FAKEMATCH: two locals, the initial time and the number of collisions. With a local
            // for each, the compiler gives other variables other places on the stack.
            FLOAT RandomValue;

            UBOOL bMoves = !(Particle.Flags & PARTICLE_AtRest) || CoordinateSystem == PTCS_Relative;
            if (Particle.Flags & PARTICLE_Spawned) {
                bMoves = 0;
                Particle.Flags &= ~PARTICLE_Spawned;
            } else {
                Particle.Time += DeltaTime;
            }

            if (Particle.Time > Particle.MaxLifetime) {
                if (!RespawnDeadParticles) {
                    Particle.Flags &= ~PARTICLE_Active;
                    DeadParticles++;
                    continue;
                }
                RandomValue = bUseSynchedRand ? InitialTimeRange.GetSynchedRand()
                                              : InitialTimeRange.GetRand();
                FLOAT SpawnTime;
                if (Particle.MaxLifetime != 0.f)
                    SpawnTime = fmod(Particle.Time - Particle.MaxLifetime + RandomValue,
                                     Particle.MaxLifetime);
                else
                    SpawnTime = 0.f;
                SpawnParticle(Index, SpawnTime, 0, 0, GDefaultVector);
            } else if (bMoves) {
                Particle.Velocity += DeltaTime * curVelocity;
                Particle.OldLocation = Particle.Location;
                Particle.Location += DeltaTime * Particle.Velocity;
            }

            UBOOL bCollided = 0;
            FVector HitNormal = GDefaultVector;
            FVector HitLocation = GDefaultVector;
            if (bMoves && CoordinateSystem != PTCS_Relative) {
                if (UseCollision) {
                    FEmptyCheckResult Hit;
                    FVector Extent = RealExtentMultiplier *
                                     (Particle.Location - Particle.OldLocation).SafeNormal() *
                                     Particle.Size;
                    if (!Owner->GetLevel()->SingleLineCheck(Hit, Owner,
                                                            Particle.Location + Extent,
                                                            Particle.OldLocation, 4,
                                                            GDefaultVector) &&
                        Hit.Time > 0.f) {
                        HitNormal = Hit.Normal;
                        HitLocation = Hit.Location - Extent;
                        bCollided = 1;
                    }
                }
                if (UseCollisionPlanes && !bCollided) {
                    for (INT i = 0; i < CollisionPlanes.Num(); i++) {
                        const FPlane &Plane = CollisionPlanes(i);
                        if (Sgn(Plane.PlaneDot(Particle.Location)) !=
                            Sgn((Plane | Particle.OldLocation) - Plane.W)) {
                            HitLocation = FLinePlaneIntersection(Particle.Location,
                                                                 Particle.OldLocation, Plane);
                            HitNormal = Plane;
                            bCollided = 1;
                            break;
                        }
                    }
                }

                if (bCollided) {
                    RandomValue =
                        bUseSynchedRand ? MaxCollisions.GetSynchedRand() : MaxCollisions.GetRand();
                    if (UseMaxCollisions && Particle.HitCount + 1 >= appFloor(RandomValue)) {
                        if (RespawnDeadParticles) {
                            SpawnParticle(Index, DeltaTime * 0.5, 0, 0, GDefaultVector);
                        } else {
                            Particle.Flags &= ~PARTICLE_Active;
                            DeadParticles++;
                            continue;
                        }
                    } else {
                        Particle.Velocity -= 0.5f * (DeltaTime * curVelocity);
                        Particle.Velocity = Particle.Velocity.MirrorByVector(HitNormal);
                        if (bUseSynchedRand) {
                            Particle.Velocity *= DampingFactorRange.GetSynchedRand();
                            if (DampRotation)
                                Particle.SpinsPerSecond *=
                                    RotationDampingFactorRange.GetSynchedRand();
                        } else {
                            Particle.Velocity *= DampingFactorRange.GetRand();
                            if (DampRotation)
                                Particle.SpinsPerSecond *= RotationDampingFactorRange.GetRand();
                        }
                        Particle.Location = HitNormal * 0.01f + HitLocation;
                        Particle.OldLocation = Particle.Location;
                        Particle.HitCount++;
                    }

                    if (SpawnFromOtherEmitter >= 0) {
                        UParticleEmitter *Other = Owner->Emitters(SpawnFromOtherEmitter);
                        if (Other->Initialized && Other->Owner && DeltaTime != 0.f) {
                            for (INT i = 0; i < SpawnAmount; i++) {
                                Other->SpawnParticle(Other->ParticleIndex, DeltaTime, 0,
                                                     SPAWN_NoGlobalOffset | SPAWN_NoOwnerLocation,
                                                     HitLocation + HitNormal * 0.01f);
                                if (UseSpawnedVelocityScale) {
                                    FParticle &Spawned = Other->Particles(Other->ParticleIndex);
                                    if (bUseSynchedRand)
                                        Spawned.Velocity +=
                                            HitNormal * SpawnedVelocityScaleRange.GetSynchedRand();
                                    else
                                        Spawned.Velocity +=
                                            HitNormal * SpawnedVelocityScaleRange.GetRand();
                                }
                                Other->ActiveParticles =
                                    Max(Other->ActiveParticles, Other->ParticleIndex + 1);
                                Other->ParticleIndex =
                                    (Other->ParticleIndex + 1) % Other->MaxActiveParticles;
                            }
                        }
                    }
                }
            }

            FLOAT SizeFactor = 1.f;
            FLOAT Time = Particle.Time;
            FColor Color(255, 255, 255, 255);
            INT BlendingMode = Material ? Material->GetBlendingMode() : 0;
            FLOAT RelativeTime =
                Particle.MaxLifetime != 0.f ? Clamp(Time / Particle.MaxLifetime, 0.f, 1.f) : 0.f;

            if (UseSizeScale) {
                if (UseRegularSizeScale) {
                    SizeFactor = 1.f / (Particle.Time + 1.f);
                } else if (Particle.MaxLifetime != 0.f) {
                    FLOAT Phase = appFractional((SizeScaleRepeats + 1.f) * RelativeTime);
                    for (INT i = 0; i < SizeScale.Num(); i++) {
                        if (SizeScale(i).RelativeTime >= Phase) {
                            FLOAT Size2 = SizeScale(i).RelativeSize;
                            FLOAT Time2 = SizeScale(i).RelativeTime;
                            FLOAT Size1;
                            FLOAT Time1;
                            if (i) {
                                Size1 = SizeScale(i - 1).RelativeSize;
                                Time1 = SizeScale(i - 1).RelativeTime;
                            } else {
                                Size1 = 1.f;
                                Time1 = 0.f;
                            }
                            SizeFactor = Lerp(Size1, Size2, StepAlpha(Phase, Time1, Time2));
                            break;
                        }
                    }
                }
            }
            Particle.Size = SizeFactor * Particle.StartSize;

            if (UseColorScale && Particle.MaxLifetime != 0.f) {
                FLOAT Phase = appFractional((ColorScaleRepeats + 1.f) * RelativeTime);
                for (INT i = 0; i < ColorScale.Num(); i++) {
                    if (ColorScale(i).RelativeTime >= Phase) {
                        FColor Color2 = ColorScale(i).Color;
                        FLOAT Time2 = ColorScale(i).RelativeTime;
                        FColor Color1;
                        FLOAT Time1;
                        if (i) {
                            Color1 = ColorScale(i - 1).Color;
                            Time1 = ColorScale(i - 1).RelativeTime;
                        } else {
                            Color1 = FColor(255, 255, 255, 255);
                            Time1 = 0.f;
                        }
                        FLOAT Alpha = StepAlpha(Phase, Time1, Time2);
                        Color.R = Lerp(Color1.R, Color2.R, Alpha);
                        Color.G = Lerp(Color1.G, Color2.G, Alpha);
                        Color.B = Lerp(Color1.B, Color2.B, Alpha);
                        if (BlendingMode == Blending_Alpha)
                            Color.A = Lerp(Color1.A, Color2.A, Alpha);
                        else
                            Color.A = 255;
                        break;
                    }
                }
            }

            if (ModulateColorByLighting) {
                Color.R = (BYTE)(Color.R * (Particle.ColorMultiplier.X *
                                            (AverageLightingColor.R * (1.f / 255.f))));
                Color.G = (BYTE)(Color.G * (Particle.ColorMultiplier.Y *
                                            (AverageLightingColor.G * (1.f / 255.f))));
                Color.B = (BYTE)(Color.B * (Particle.ColorMultiplier.Z *
                                            (AverageLightingColor.B * (1.f / 255.f))));
            } else {
                Color.R = (BYTE)(Color.R * Particle.ColorMultiplier.X);
                Color.G = (BYTE)(Color.G * Particle.ColorMultiplier.Y);
                Color.B = (BYTE)(Color.B * Particle.ColorMultiplier.Z);
            }

            Particle.FadeFactor = 0.f;
            if ((FadeOut && Time > FadeOutStartTime && Particle.MaxLifetime != FadeOutStartTime) ||
                (FadeIn && Time < FadeInEndTime && FadeInEndTime != 0.f)) {
                // Two assertions, because one alone would expand the Clamp calls below. What they
                // test is a guess.
                check(Time >= 0.f);
                check(Time >= 0.f);
                FPlane Factor;
                FLOAT Fade;
                if (FadeOut && Time > FadeOutStartTime) {
                    Factor = FadeOutFactor;
                    Fade = (Time - FadeOutStartTime) / (Particle.MaxLifetime - FadeOutStartTime);
                    Fade *= 255.f;
                } else {
                    Factor = FadeInFactor;
                    Fade = (FadeInEndTime - Time) / FadeInEndTime;
                    Fade *= 255.f;
                }
                FLOAT AlphaFade = Factor.W * Fade;
                Particle.FadeFactor = AlphaFade;
                if (BlendingMode == Blending_Modulated)
                    Color = FColor(127, 127, 127, 255 - (INT)AlphaFade);
                else if (BlendingMode == Blending_Alpha)
                    Color.A = (BYTE)Clamp(Color.A - AlphaFade, 0.f, 255.f);
                else
                    Color = FColor((BYTE)Clamp(Color.R - Factor.X * Fade, 0.f, 255.f),
                                   (BYTE)Clamp(Color.G - Factor.Y * Fade, 0.f, 255.f),
                                   (BYTE)Clamp(Color.B - Factor.Z * Fade, 0.f, 255.f),
                                   (BYTE)Clamp(Color.A - AlphaFade, 0.f, 255.f));
            }
            Particle.Color = Color;

            switch (CoordinateSystem) {
            case PTCS_Independent:
                BoundingBox += Particle.Location;
                break;
            case PTCS_Relative: {
                FCoords Coords = GMath.UnitCoords * Owner->Rotation;
                BoundingBox += Particle.Location.TransformPointBy(Coords) + Owner->Location;
                break;
            }
            case PTCS_Absolute:
                BoundingBox += Particle.Location;
                break;
            }

            if (MaxAbsVelocity.X != 0.f)
                Particle.Velocity.X =
                    Clamp(Particle.Velocity.X, -MaxAbsVelocity.X, MaxAbsVelocity.X);
            if (MaxAbsVelocity.Y != 0.f)
                Particle.Velocity.Y =
                    Clamp(Particle.Velocity.Y, -MaxAbsVelocity.Y, MaxAbsVelocity.Y);
            if (MaxAbsVelocity.Z != 0.f)
                Particle.Velocity.Z =
                    Clamp(Particle.Velocity.Z, -MaxAbsVelocity.Z, MaxAbsVelocity.Z);

            if (bUseSynchedRand)
                Particle.Velocity -=
                    Particle.Velocity * VelocityLossRange.GetSynchedRand() * DeltaTime;
            else
                Particle.Velocity -= VelocityLossRange.GetRand() * Particle.Velocity * DeltaTime;
            if (bCollided && MinSquaredVelocity != 0.f &&
                Particle.Velocity.SizeSquared() < MinSquaredVelocity)
                Particle.Flags |= PARTICLE_AtRest;
        }

        FLOAT MaxScale = 1.f;
        if (UseSizeScale && !UseRegularSizeScale) {
            for (INT i = 0; i < SizeScale.Num(); i++)
                MaxScale = Max(SizeScale(i).RelativeSize, MaxScale);
        }
        MaxSizeScale = MaxScale;

        if ((DeadParticles >= MaxActiveParticles || ActiveParticles == DeadParticles) &&
            Rate == 0.f && !RespawnDeadParticles)
            AllParticlesDead = 1;
        else
            AllParticlesDead = 0;
        return ActiveParticles - DeadParticles;
    }
    return 0;
}
