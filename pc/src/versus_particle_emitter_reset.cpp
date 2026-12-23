// versus_particle_emitter_reset.cpp -- ParticleEmitter virtual slot 24, which restarts an
// emitter
#include "versus_build.h"
#include "versus_particle_emitter_natives.h"

// UParticleEmitter::ResetEmitter
// Clears the emitter's counters and draws its two random start values. The Trigger native
// calls it when unk_1e4_1 is set.
void UParticleEmitter::ResetEmitter()
{
    ActiveParticles = 0;
    Particles.ArrayMax = 0;
    OtherIndex = 0;
    AllParticlesDead = 0;
    WarmedUp = 0;
    Owner = 0;
    InitialDelay = RandBetween(unk_318, unk_31c);
    TimeTillReset = RandBetween(unk_154, unk_158);
}
