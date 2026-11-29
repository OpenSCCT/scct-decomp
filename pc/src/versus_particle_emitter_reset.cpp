// versus_particle_emitter_reset.cpp -- ParticleEmitter virtual slot 24, which restarts an
// emitter
#include "versus_build.h"
#include "versus_particle_emitter_natives.h"

// UParticleEmitter::VirtualSlot24
// Clears the emitter's counters and draws its two random start values. The Trigger native
// calls it when unk_1e4_1 is set.
void UParticleEmitter::VirtualSlot24()
{
    unk_3b0 = 0;
    unk_3a4.ArrayMax = 0;
    unk_3b8 = 0;
    unk_1e4_4 = 0;
    unk_1e4_5 = 0;
    unk_39c = 0;
    unk_3bc = RandBetween(unk_318, unk_31c);
    unk_3c0 = RandBetween(unk_154, unk_158);
}
