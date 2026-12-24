// particle_emitter_life.cpp -- an emitter of particles is set up, started again and scaled, and spawns what is due
#include "../script/script_frame.h"
#include "../render/vertex_streams.h"
#include "particle_emitter.h"
#include "random_ranges.h"

// UParticleEmitter::PostLoad: overrides UObject::PostLoad.
void UParticleEmitter::PostLoad()
{
    UObject::PostLoad();
    if (!GSaveCacheIds)
        Initialize(MaxParticles);
}

// UParticleEmitter::execSpawnParticle: the native behind SpawnParticle in scripts.
void UParticleEmitter::execSpawnParticle(FFrame &Stack, void *const Result)
{
    P_GET_INT(Amount);
    P_FINISH;
    Amount = Clamp(Amount, 0, MaxActiveParticles);
    for (INT i = 0; i < Amount; i++) {
        SpawnParticle(ParticleIndex, 0.f, 0, 0, GDefaultVector);
        ActiveParticles = Max(ActiveParticles, ParticleIndex + 1);
        ParticleIndex++;
        ParticleIndex = ParticleIndex % MaxActiveParticles;
    }
}

// UParticleEmitter::Reset: starts the emitter again. The name is that of the Versus function with the same work.
void UParticleEmitter::Reset()
{
    ActiveParticles = 0;
    ParticleIndex = 0;
    OtherIndex = 0;
    AllParticlesDead = 0;
    WarmedUp = 0;
    Owner = 0;
    if (bUseSynchedRand) {
        InitialDelay = InitialDelayRange.GetSynchedRand();
        TimeTillReset = AutoResetTimeRange.GetSynchedRand();
    } else {
        InitialDelay = InitialDelayRange.GetRand();
        TimeTillReset = AutoResetTimeRange.GetRand();
    }
}

// UParticleEmitter::Scale: makes the emitter larger or smaller. The name is that of the Versus function with the same work.
void UParticleEmitter::Scale(FLOAT Factor)
{
    StartLocationRange *= Factor;
    StartSizeRange *= Factor;
    StartVelocityRange *= Factor;
    MaxAbsVelocity *= Factor;
    StartLocationPolarRange.Z.Min *= Factor;
    StartLocationPolarRange.Z.Max *= Factor;
}

// UParticleEmitter::SpawnParticles: spawns what is due. The result is the part of a particle that is left over.
FLOAT UParticleEmitter::SpawnParticles(FLOAT OldLeftover, FLOAT Rate, FLOAT DeltaTime)
{
    if (Rate <= 0.f || !Owner)
        return 0.f;
    FLOAT NewLeftover = OldLeftover + DeltaTime * Rate;
    INT Number = appFloor(NewLeftover);
    NewLeftover = NewLeftover - Number;
    FLOAT Increment = 1.f / Rate;
    FLOAT StartTime = DeltaTime + OldLeftover * Increment - Increment;
    Number = Clamp(Number, 0, MaxActiveParticles);
    for (INT i = 0; i < Number; i++) {
        SpawnParticle(ParticleIndex, StartTime - i * Increment, PARTICLE_Spawned, 0, GDefaultVector);
        ActiveParticles = Max(ActiveParticles, ParticleIndex + 1);
        ParticleIndex++;
        ParticleIndex = ParticleIndex % MaxActiveParticles;
    }
    return NewLeftover;
}

// UParticleEmitter::Initialize: makes room for the particles.
void UParticleEmitter::Initialize(INT InMaxParticles)
{
    Particles.Empty(InMaxParticles);
    Particles.Add(InMaxParticles);
    Reset();
    RealExtentMultiplier = ExtentMultiplier;
    curVelocity = Acceleration;
    MaxActiveParticles = InMaxParticles;
    Initialized = 1;
}

// UParticleEmitter::CleanUp: gives the particles back.
void UParticleEmitter::CleanUp()
{
    Particles.Empty();
    ActiveParticles = 0;
    ParticleIndex = 0;
    Initialized = 0;
}
