// particle_emitter_update.cpp -- the per-frame update of a particle emitter

#include "particle_update_types.h"

// FAKEMATCH: the originals are members of FVector in versus/math/core_math.h. Retail expands them in this
// function although the inliner's budget is spent, which __forceinline stands for. The names are invented.
__forceinline FVector Reflect(const FVector &V, const FVector &Normal)
{
    return V - Normal * ((V | Normal) * 2.0f);
}

__forceinline FVector AddTo(FVector &V, const FVector &Other)
{
    V.X += Other.X;
    V.Y += Other.Y;
    V.Z += Other.Z;
    return V;
}

// UParticleEmitter::UpdateParticles
// Spawns the particles that are due, moves the live ones, bounces them off the level and gives
// each its size, velocity and color for its age. Returns the number of live particles.
INT UParticleEmitter::UpdateParticles(FLOAT DeltaTime)
{
    BoundingBox.Init();
    INT DeadParticles = 0;
    if (Owner) {
        if (AddLocationFromOtherEmitter >= 0)
            AddLocationFromOtherEmitter = MinInt(AddLocationFromOtherEmitter,
                                                 Owner->Emitters.Num() - 1);
        if (AddVelocityFromOtherEmitter >= 0)
            AddVelocityFromOtherEmitter = MinInt(AddVelocityFromOtherEmitter,
                                                 Owner->Emitters.Num() - 1);
        if (SpawnFromOtherEmitter >= 0)
            SpawnFromOtherEmitter = MinInt(SpawnFromOtherEmitter, Owner->Emitters.Num() - 1);

        FLOAT Rate;
        if (ActiveParticles < MaxActiveParticles) {
            if (AutomaticInitialSpawning)
                Rate = MaxActiveParticles / LifetimeRange.GetCenter();
            else
                Rate = InitialParticlesPerSecond;
        } else {
            Rate = ParticlesPerSecond;
        }
        if (CurrentSpawnOnTrigger)
            Rate += SpawnOnTriggerPPS;

        if (Rate > 0.0f && !KillPending)
            PPSFraction = SpawnParticles(PPSFraction, Rate, DeltaTime);
        if (!KillPending) {
            INT Count = Clamp(DeferredParticles, 0, MaxActiveParticles);
            for (INT i = 0; i < Count; i++) {
                SpawnParticle(ParticleIndex, 0.0f, 0, 0, GMath_Zero);
                ActiveParticles = Max(ActiveParticles, ParticleIndex + 1);
                ParticleIndex++;
                ParticleIndex = ParticleIndex % MaxActiveParticles;
            }
            DeferredParticles = 0;
        }

        for (INT Index = 0; Index < Min(MaxActiveParticles, ActiveParticles); Index++) {
            FParticle &Particle = Particles(Index);
            if (!(Particle.Flags & ParticleFlag_Active)) {
                DeadParticles++;
                continue;
            }

            UBOOL bMoves = !(Particle.Flags & ParticleFlag_AtRest) ||
                           CoordinateSystem == PTCS_Relative;
            if (Particle.Flags & ParticleFlag_Spawned) {
                bMoves = 0;
                Particle.Flags &= ~ParticleFlag_Spawned;
            } else {
                Particle.Time += DeltaTime;
            }

            if (Particle.Time > Particle.MaxLifetime) {
                if (!RespawnDeadParticles) {
                    Particle.Flags &= ~ParticleFlag_Active;
                    DeadParticles++;
                    continue;
                }
                FLOAT Overtime = Particle.Time - Particle.MaxLifetime + InitialTimeRange.GetRand();
                FLOAT SpawnTime;
                if (Particle.MaxLifetime != 0.0f)
                    SpawnTime = fmod(Overtime, Particle.MaxLifetime);
                else
                    SpawnTime = 0.0f;
                SpawnParticle(Index, SpawnTime, 0, 0, GMath_Zero);
            } else if (bMoves) {
                AddTo(Particle.Velocity, Acceleration * DeltaTime);
                Particle.OldLocation = Particle.Location;
                AddTo(Particle.Location, Particle.Velocity * Particle.VelocityMultiplier * DeltaTime);
                if (UseRevolution) {
                    FVector Arm = Particle.Location - Particle.RevolutionCenter;
                    Arm = Arm.RotateAngleAxis(appTrunc(Particle.RevolutionsMultiplier.X *
                                                       Particle.RevolutionsPerSecond.X * DeltaTime *
                                                       65535.0f), GMath_UnitX);
                    Arm = Arm.RotateAngleAxis(appTrunc(Particle.RevolutionsMultiplier.Y *
                                                       Particle.RevolutionsPerSecond.Y * DeltaTime *
                                                       65535.0f), GMath_UnitY);
                    Arm = Arm.RotateAngleAxis(appTrunc(Particle.RevolutionsMultiplier.Z *
                                                       Particle.RevolutionsPerSecond.Z * DeltaTime *
                                                       65535.0f), GMath_UnitZ);
                    Particle.Location = Arm + Particle.RevolutionCenter;
                }
            }

            UBOOL bCollided = 0;
            FVector HitLocation = GMath_Zero;
            if (bMoves && CoordinateSystem != PTCS_Relative && UseCollision) {
                FVector Extent = (Particle.Location - Particle.OldLocation).SafeNormal() *
                                 RealExtentMultiplier * Particle.Size;
                FCheckResult Hit;
                if (!Owner->GetLevel()->SingleLineCheck(Hit, Owner,
                                                        Particle.Location + Extent,
                                                        Particle.OldLocation, 0x84,
                                                        GMath_Zero)) {
                    HitLocation = Hit.Location - Extent;
                    bCollided = 1;

                    if (CollisionSound != PTSC_None && Owner->GetLevel()->Engine->Audio) {
                        INT SoundIndex = 0;
                        switch (CollisionSound) {
                        case PTSC_LinearGlobal:
                            SoundIndex = CurrentCollisionSoundIndex++;
                            break;
                        case PTSC_LinearLocal:
                            SoundIndex = Particle.HitCount;
                            break;
                        case PTSC_Random:
                            SoundIndex = appTrunc(appSRand() * 1000.0f);
                            break;
                        }
                        // Retail compares the width in place and calls Size below.
                        FLOAT Range = CollisionSoundIndex.GetMax() - CollisionSoundIndex.GetMin();
                        SoundIndex = SoundIndex % appTrunc(Range != 0.0f ?
                                                           CollisionSoundIndex.Size() + 1.0f :
                                                           Sounds.Num());
                        SoundIndex += appTrunc(CollisionSoundIndex.Min);
                        SoundIndex = Clamp(SoundIndex, 0, Sounds.Num() - 1);
                        FLOAT SoundProbability = Sounds(SoundIndex).Probability.GetRand();
                        FLOAT Probability = CollisionSoundProbability.GetRand();
                        if (appSRand() <= Probability * SoundProbability)
                            Owner->GetLevel()->Engine->Audio->PlaySound(
                                Owner, 0, Sounds(SoundIndex).Sound, HitLocation,
                                Sounds(SoundIndex).Volume.GetRand() * Owner->TransientSoundVolume,
                                Sounds(SoundIndex).Radius.GetRand(),
                                Sounds(SoundIndex).Pitch.GetRand(), 0x40, 0.0f, 0.0f, -1);
                    }

                    if (UseMaxCollisions &&
                        Particle.HitCount + 1 >= appFloor(MaxCollisions.GetRand())) {
                        if (RespawnDeadParticles) {
                            SpawnParticle(Index, DeltaTime * 0.5, 0, 0, GMath_Zero);
                        } else {
                            Particle.Flags &= ~ParticleFlag_Active;
                            DeadParticles++;
                            continue;
                        }
                    } else {
                        Particle.Velocity -= Acceleration * DeltaTime * 0.5f;
                        Particle.Velocity = Reflect(Particle.Velocity, Hit.Normal);
                        Particle.Velocity *= DampingFactorRange.GetRand();
                        if (DampRotation)
                            Particle.SpinsPerSecond *= RotationDampingFactorRange.GetRand();
                        Particle.Location = Hit.Normal * 0.01f + HitLocation;
                        Particle.OldLocation = Particle.Location;
                        Particle.HitCount++;
                    }

                    if (SpawnFromOtherEmitter >= 0) {
                        UParticleEmitter *Other = Owner->Emitters(SpawnFromOtherEmitter);
                        if (Other->Initialized && Other->Owner && DeltaTime != 0.0f) {
                            for (INT i = 0; i < SpawnAmount; i++) {
                                Other->SpawnParticle(Other->ParticleIndex, DeltaTime, 0, 3,
                                                     Hit.Normal * 0.01f + HitLocation);
                                if (UseSpawnedVelocityScale) {
                                    FParticle &Spawned = Other->Particles(Other->ParticleIndex);
                                    AddTo(Spawned.Velocity, Hit.Normal * SpawnedVelocityScaleRange.GetRand());
                                }
                                Other->ActiveParticles = Max(Other->ActiveParticles,
                                                             Other->ParticleIndex + 1);
                                Other->ParticleIndex = (Other->ParticleIndex + 1) %
                                                       Other->MaxActiveParticles;
                            }
                        }
                    }
                }
            }

            FLOAT SizeFactor = 1.0f;
            FLOAT Time = Particle.Time;
            FColor Color(255, 255, 255, 255);
            FLOAT RelativeTime = Particle.MaxLifetime != 0.0f ?
                                 Clamp(Time / Particle.MaxLifetime, 0.0f, 1.0f) : 0.0f;

            if (UseSizeScale) {
                if (UseRegularSizeScale) {
                    SizeFactor = 1.0f / (Particle.Time + 1.0f);
                } else if (Particle.MaxLifetime != 0.0f) {
                    FLOAT Phase = appFractional((SizeScaleRepeats + 1.0f) * RelativeTime);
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
                                Size1 = 1.0f;
                                Time1 = 0.0f;
                            }
                            FLOAT Alpha;
                            if (Time2 != 0.0f)
                                Alpha = (Phase - Time1) / (Time2 - Time1);
                            else
                                Alpha = 1.0f;
                            SizeFactor = Lerp(Size1, Size2, Alpha);
                            break;
                        }
                    }
                }
            }
            Particle.Size = Particle.StartSize * SizeFactor;

            if (UseVelocityScale && Particle.MaxLifetime != 0.0f) {
                FLOAT Phase = appFractional((VelocityScaleRepeats + 1.0f) * RelativeTime);
                for (INT i = 0; i < VelocityScale.Num(); i++) {
                    if (VelocityScale(i).RelativeTime >= Phase) {
                        FVector Scale2 = VelocityScale(i).RelativeVelocity;
                        FLOAT Time2 = VelocityScale(i).RelativeTime;
                        FVector Scale1;
                        FLOAT Time1;
                        if (i) {
                            Scale1 = VelocityScale(i - 1).RelativeVelocity;
                            Time1 = VelocityScale(i - 1).RelativeTime;
                        } else {
                            Scale1 = *GHSVWhite;
                            Time1 = 0.0f;
                        }
                        FLOAT Alpha;
                        if (Time2 != 0.0f)
                            Alpha = (Phase - Time1) / (Time2 - Time1);
                        else
                            Alpha = 1.0f;
                        Particle.VelocityMultiplier = Lerp(Scale1, Scale2, Alpha);
                        break;
                    }
                }
            }

            if (UseRevolutionScale && Particle.MaxLifetime != 0.0f) {
                FLOAT Phase = appFractional((RevolutionScaleRepeats + 1.0f) * RelativeTime);
                for (INT i = 0; i < RevolutionScale.Num(); i++) {
                    if (RevolutionScale(i).RelativeTime >= Phase) {
                        FVector Scale2 = RevolutionScale(i).RelativeRevolution;
                        FLOAT Time2 = RevolutionScale(i).RelativeTime;
                        FVector Scale1;
                        FLOAT Time1;
                        if (i) {
                            Scale1 = RevolutionScale(i - 1).RelativeRevolution;
                            Time1 = RevolutionScale(i - 1).RelativeTime;
                        } else {
                            Scale1 = *GHSVWhite;
                            Time1 = 0.0f;
                        }
                        FLOAT Alpha;
                        if (Time2 != 0.0f)
                            Alpha = (Phase - Time1) / (Time2 - Time1);
                        else
                            Alpha = 1.0f;
                        Particle.RevolutionsMultiplier = Lerp(Scale1, Scale2, Alpha);
                        break;
                    }
                }
            }

            if (UseColorScale && Particle.MaxLifetime != 0.0f) {
                FLOAT Phase = appFractional((ColorScaleRepeats + 1.0f) * RelativeTime);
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
                            Time1 = 0.0f;
                        }
                        FLOAT Alpha;
                        if (Time2 != 0.0f)
                            Alpha = (Phase - Time1) / (Time2 - Time1);
                        else
                            Alpha = 1.0f;
                        Color.R = LerpByte(Color1.R, Color2.R, Alpha);
                        Color.G = LerpByte(Color1.G, Color2.G, Alpha);
                        Color.B = LerpByte(Color1.B, Color2.B, Alpha);
                        if (DrawStyle == PTDS_AlphaBlend)
                            Color.A = LerpByte(Color1.A, Color2.A, Alpha);
                        else
                            Color.A = 255;
                        break;
                    }
                }
            }

            Color.R = appTrunc(Color.R * Particle.ColorMultiplier.X);
            Color.G = appTrunc(Color.G * Particle.ColorMultiplier.Y);
            Color.B = appTrunc(Color.B * Particle.ColorMultiplier.Z);

            if ((FadeOut && Time > FadeOutStartTime && Particle.MaxLifetime != FadeOutStartTime) ||
                (FadeIn && Time < FadeInEndTime && FadeInEndTime != 0.0f)) {
                FPlane Factor;
                FLOAT Fade;
                if (FadeOut && Time > FadeOutStartTime) {
                    Fade = (Time - FadeOutStartTime) / (Particle.MaxLifetime - FadeOutStartTime);
                    Factor = FadeOutFactor;
                    Fade *= 255.0f;
                } else {
                    Fade = (FadeInEndTime - Time) / FadeInEndTime;
                    Factor = FadeInFactor;
                    Fade *= 255.0f;
                }
                if (DrawStyle == PTDS_Modulated)
                    Color = FColor(127, 127, 127, 255 - appTrunc(Factor.W * Fade));
                else if (DrawStyle == PTDS_AlphaBlend)
                    Color.A = appTrunc(Clamp(Color.A - Factor.W * Fade, 0.0f, 255.0f));
                else {
                    INT R = appTrunc(Clamp(Color.R - Factor.X * Fade, 0.0f, 255.0f));
                    INT G = appTrunc(Clamp(Color.G - Factor.Y * Fade, 0.0f, 255.0f));
                    INT B = appTrunc(Clamp(Color.B - Factor.Z * Fade, 0.0f, 255.0f));
                    INT A = appTrunc(Clamp(Color.A - Factor.W * Fade, 0.0f, 255.0f));
                    Color = FColor(R, G, B, A);
                }
            }
            Particle.Color = Color;

            switch (CoordinateSystem) {
            case PTCS_Independent:
                BoundingBox += Particle.Location;
                break;
            case PTCS_Relative:
                {
                    FCoords Coords = GMath.UnitCoords * Owner->Rotation;
                    BoundingBox += Particle.Location.TransformPointBy(Coords) + Owner->Location;
                }
                break;
            case PTCS_Absolute:
                BoundingBox += Particle.Location;
                break;
            }

            if (MaxAbsVelocity.X != 0.0f)
                Particle.Velocity.X = Clamp(Particle.Velocity.X, -MaxAbsVelocity.X,
                                            MaxAbsVelocity.X);
            if (MaxAbsVelocity.Y != 0.0f)
                Particle.Velocity.Y = Clamp(Particle.Velocity.Y, -MaxAbsVelocity.Y,
                                            MaxAbsVelocity.Y);
            if (MaxAbsVelocity.Z != 0.0f)
                Particle.Velocity.Z = Clamp(Particle.Velocity.Z, -MaxAbsVelocity.Z,
                                            MaxAbsVelocity.Z);

            Particle.Velocity -= Particle.Velocity * VelocityLossRange.GetRand() * DeltaTime;
            if (bCollided && MinSquaredVelocity != 0.0f &&
                Particle.Velocity.SizeSquared() < MinSquaredVelocity)
                Particle.Flags |= ParticleFlag_AtRest;

            VirtualSlot30(DeltaTime, Index);
        }

        FLOAT MaxScale = 1.0f;
        if (UseSizeScale && !UseRegularSizeScale) {
            for (INT i = 0; i < SizeScale.Num(); i++)
                MaxScale = Max(SizeScale(i).RelativeSize, MaxScale);
        }
        MaxSizeScale = MaxScale;

        if ((DeadParticles >= MaxActiveParticles || ActiveParticles == DeadParticles) &&
            Rate == 0.0f && !RespawnDeadParticles)
            AllParticlesDead = 1;
        else
            AllParticlesDead = 0;
        return ActiveParticles - DeadParticles;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit. The two vector pointers count as escaping, so
// the compiler loads them again after a store it cannot follow, as retail does.
void Escape(const void *);
INT Driver_UpdateParticles(UParticleEmitter *Emitter, FLOAT DeltaTime)
{
    Escape(&GHSVWhite);
    Escape((void *)&GMath_Zero);
    return Emitter->UParticleEmitter::UpdateParticles(DeltaTime);
}

// Link context: these bodies give the calls their register conventions. A body with an RVA above it
// is recorded in a unit of its own at that address. The two marked FAKEMATCH do the same work as
// retail's functions with other instructions.

// The link reads the functions below as context. Other sources record them.

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// RVA 0xaf050
__declspec(noinline) FVector FRangeVector::GetRand() const
{
    return FVector(X.GetRand(), Y.GetRand(), Z.GetRand());
}

// RVA 0x4f820
__declspec(noinline) FBox &FBox::operator+=(const FVector &Other)
{
    if (IsValid()) {
        Min.X = ::Min(Min.X, Other.X);
        Min.Y = ::Min(Min.Y, Other.Y);
        Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X);
        Max.Y = ::Max(Max.Y, Other.Y);
        Max.Z = ::Max(Max.Z, Other.Z);
    } else {
        Max = Other;
        Min = Max;
    }
    return *this;
}

// RVA 0x50d30
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// RVA 0x40ba0
__declspec(noinline) FVector FVector::RotateAngleAxis(const INT Angle, const FVector &Axis) const
{
    FLOAT S, C;
    GMath.SinCos(Angle, &S, &C);

    const FLOAT XS = Axis.X * S;
    const FLOAT YS = Axis.Y * S;
    const FLOAT ZS = Axis.Z * S;

    const FLOAT OMC = 1.f - C;

    const FLOAT XY = (Axis.Y * Axis.X) * OMC;
    const FLOAT YZ = (Axis.Z * Axis.Y) * OMC;
    const FLOAT ZX = (Axis.Z * Axis.X) * OMC;

    return FVector(
        ((Axis.X * Axis.X) * OMC + C) * X + (XY - ZS) * Y + (ZX + YS) * Z,
        (XY + ZS) * X + ((Axis.Y * Axis.Y) * OMC + C) * Y + (YZ - XS) * Z,
        (ZX - YS) * X + (YZ + XS) * Y + ((Axis.Z * Axis.Z) * OMC + C) * Z);
}

inline FVector TransformVectorBy(const FVector &V, const FCoords &Coords)
{
    FVector Temp;
    ASMTransformVector(Coords, V, Temp);
    return Temp;
}

// FAKEMATCH: the original is FCoords::operator*=(const FCoords &), 0x40ca0
__declspec(noinline) FCoords &FCoords::operator*=(const FCoords &Other)
{
    Origin = Origin.TransformPointBy(Other);
    XAxis = TransformVectorBy(XAxis, Other);
    YAxis = TransformVectorBy(YAxis, Other);
    ZAxis = TransformVectorBy(ZAxis, Other);
    return *this;
}

// FAKEMATCH: the original is FCoords::operator*=(const FRotator &), 0x40d90
__declspec(noinline) FCoords &FCoords::operator*=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, +S, 0.f), FVector(-S, +C, 0.f), GMath_UnitZ);
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, 0.f, +S), GMath_UnitY, FVector(-S, 0.f, +C));
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, +C, -S), FVector(0.f, +S, +C));
    return *this;
}

// RVA 0x40f40
__declspec(noinline) FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FCoords(*this) *= Rot;
}
