// particle_emitter_spawning.cpp -- bringing one particle of an emitter to life
#include <math.h>
#include "../core/compiled_out_check.h"
#include "../math/app_math.h"
#include "particle_emitter.h"
#include "random_vectors.h"

#define DEGREES_TO_RADIANS (3.1415 / 180)

// FAKEMATCH: these are the inline functions of random_ranges.h. The original compiler called them from SpawnParticle; what
// kept it from expanding them there is not known.
__declspec(noinline) FLOAT FRange::GetSynchedRand() const { return Max + (Min - Max) * appFrand(); }
__declspec(noinline) FLOAT FRange::GetRand() const { return Max + (Min - Max) * appFrandRaw(); }

// A random vector that is neither longer than 1 nor shorter than 0.1, brought to length 1.
// The name is invented.
static FVector VRand()                                      // 0x11c640
{
    FVector Result;
    FLOAT Length;
    do {
        Result = FVector(1.f - 2.f * appFrandRaw(), 1.f - 2.f * appFrandRaw(), 1.f - 2.f * appFrandRaw());
        Length = Result.Size();
    } while (Length > 1.f || Length < 0.1f);
    return Result * (1.f / Length);
}

// UParticleEmitter::SpawnParticle: resets the particle at Index from the ranges of the emitter and places it by the emitter
// or the actor that it follows.
void UParticleEmitter::SpawnParticle(INT Index, FLOAT SpawnTime, INT Flags, INT SpawnFlags,
                                     const FVector &LocalLocationOffset)
{
    if (CannotSpawn())
        return;

    FParticle &Particle = Particles(Index);
    Particle.Location = StartLocationOffset;
    switch (StartLocationShape) {
    case PTLS_Box:
        Particle.Location += bUseSynchedRand ? StartLocationRange.GetSynchedRand() : StartLocationRange.GetRand();
        break;
    case PTLS_Sphere:
        if (bUseSynchedRand)
            Particle.Location += SphereRadiusRange.GetSynchedRand() * VRand();
        else
            Particle.Location += SphereRadiusRange.GetRand() * VRand();
        break;
    case PTLS_Polar: {
        FVector Polar;
        if (bUseSynchedRand)
            Polar = StartLocationPolarRange.GetSynchedRand();
        else
            Polar = StartLocationPolarRange.GetRand();
        // FAKEMATCH: something compiled away kept the four calls below from being expanded. What is not known.
        check(Polar.Z >= 0.f);
        FLOAT Pitch = Polar.Y * DEGREES_TO_RADIANS;
        FLOAT Yaw = Polar.X * DEGREES_TO_RADIANS;
        FVector Offset;
        Offset.X = GMath.CosFloat(Yaw) * GMath.SinFloat(Pitch) * Polar.Z;
        Offset.Y = GMath.SinFloat(Yaw) * GMath.SinFloat(Pitch) * Polar.Z;
        Offset.Z = GMath.CosFloat(Pitch) * Polar.Z;
        Particle.Location += Offset;
        break;
    }
    }

    OtherIndex++;
    if (AddLocationFromOtherEmitter >= 0) {
        UParticleEmitter *Other = Owner->Emitters(AddLocationFromOtherEmitter);
        if (Other->ActiveParticles > 0)
            Particle.Location += Other->Particles(OtherIndex % Other->ActiveParticles).Location - Owner->Location;
    }

    switch (UseRotationFrom) {
    case PTRS_Actor:
        Particle.Location = Particle.Location.TransformVectorBy(GMath.UnitCoords * RotationOffset * Owner->Rotation);
        break;
    case PTRS_Offset:
        Particle.Location = Particle.Location.TransformVectorBy(GMath.UnitCoords * RotationOffset);
        break;
    case PTRS_Normal: {
        FRotator Rotation = RotationNormal.Rotation();
        if (EffectAxis == PTEA_PositiveZ)
            Rotation.Pitch -= 16384;
        Particle.Location = Particle.Location.TransformVectorBy(GMath.UnitCoords * Rotation);
        break;
    }
    }

    switch (CoordinateSystem) {
    case PTCS_Independent:
        if (!(SpawnFlags & SPAWN_NoOwnerLocation))
            Particle.Location += Owner->Location + SpawnTime * Owner->Velocity;
        break;
    }
    if (!(SpawnFlags & SPAWN_NoGlobalOffset))
        Particle.Location += GlobalOffset;
    Particle.Location += LocalLocationOffset;
    Particle.OldLocation = Particle.Location;
    Particle.StartLocation = Particle.Location;

    if (bUseSynchedRand) {
        Particle.ColorMultiplier = ColorMultiplierRange.GetSynchedRand();
        Particle.Velocity = StartVelocityRange.GetSynchedRand();
        Particle.MaxLifetime = LifetimeRange.GetSynchedRand();
        Particle.Time = InitialTimeRange.GetSynchedRand();
        Particle.Mass = StartMassRange.GetSynchedRand();
        Particle.StartSize = StartSizeRange.GetSynchedRand();
    } else {
        Particle.ColorMultiplier = ColorMultiplierRange.GetRand();
        Particle.Velocity = StartVelocityRange.GetRand();
        Particle.MaxLifetime = LifetimeRange.GetRand();
        Particle.Time = InitialTimeRange.GetRand();
        Particle.Mass = StartMassRange.GetRand();
        Particle.StartSize = StartSizeRange.GetRand();
    }
    Particle.Time += SpawnTime;
    Particle.HitCount = 0;
    Particle.Flags = Flags | PARTICLE_Active;
    if (UniformSize) {
        Particle.StartSize.Y = Particle.StartSize.X;
        Particle.StartSize.Z = Particle.StartSize.X;
    }
    Particle.Size = Particle.StartSize;
    Particle.Velocity += SpawnTime * curVelocity;

    switch (UseRotationFrom) {
    case PTRS_Actor:
        Particle.Velocity = Particle.Velocity.TransformVectorBy(GMath.UnitCoords * RotationOffset * Owner->Rotation);
        break;
    case PTRS_Offset:
        Particle.Velocity = Particle.Velocity.TransformVectorBy(GMath.UnitCoords * RotationOffset);
        break;
    case PTRS_Normal:
        Particle.Velocity = Particle.Velocity.TransformVectorBy(GMath.UnitCoords * RotationNormal.Rotation());
        break;
    }

    if (GetVelocityDirectionFrom != PTVD_None) {
        FVector Direction;
        if (CoordinateSystem == PTCS_Relative)
            Direction = Particle.Location.SafeNormal();
        else
            Direction = (Owner->Location - Particle.Location).SafeNormal();
        switch (GetVelocityDirectionFrom) {
        case PTVD_StartPositionAndOwner:
            Particle.Velocity = -Particle.Velocity * Direction;
            break;
        case PTVD_OwnerAndStartPosition:
            Particle.Velocity = Particle.Velocity * Direction;
            break;
        case PTVD_AddRadial:
            Particle.Velocity += (bUseSynchedRand ? StartVelocityRadialRange.GetSynchedRand()
                                                  : StartVelocityRadialRange.GetRand()) * Direction;
            break;
        }
    }

    if (AddVelocityFromOtherEmitter >= 0) {
        UParticleEmitter *Other = Owner->Emitters(AddVelocityFromOtherEmitter);
        if (Other->ActiveParticles > 0) {
            FVector Multiplier;
            if (bUseSynchedRand)
                Multiplier = AddVelocityMultiplierRange.GetSynchedRand();
            else
                Multiplier = AddVelocityMultiplierRange.GetRand();
            Particle.Velocity += Multiplier * Other->Particles(OtherIndex % Other->ActiveParticles).Velocity;
        }
    }

    Particle.Location += SpawnTime * Particle.Velocity;
    if (Particle.Mass != 0.f)
        Particle.Mass = 1.f / Particle.Mass;

    if (bUseSynchedRand) {
        Particle.StartSpin = StartSpinRange.GetSynchedRand();
        Particle.SpinsPerSecond = SpinsPerSecondRange.GetSynchedRand();
    } else {
        Particle.StartSpin = StartSpinRange.GetRand();
        Particle.SpinsPerSecond = SpinsPerSecondRange.GetRand();
    }
    if (appFrandRaw() < SpinCCWorCW.X)
        Particle.SpinsPerSecond.X *= -1.f;
    if (appFrandRaw() < SpinCCWorCW.Y)
        Particle.SpinsPerSecond.Y *= -1.f;
    if (appFrandRaw() < SpinCCWorCW.Z)
        Particle.SpinsPerSecond.Z *= -1.f;
    Particle.StartSpin *= 65535.f;
    Particle.SpinsPerSecond *= 65535.f;
    Particle.ComputeUVOffset = true;

    if (Particle.Time > Particle.MaxLifetime && Particle.MaxLifetime != 0.f)
        SpawnParticle(Index, fmod(SpawnTime, Particle.MaxLifetime), 0, 0, GDefaultVector);
    AllParticlesDead = 0;
}
