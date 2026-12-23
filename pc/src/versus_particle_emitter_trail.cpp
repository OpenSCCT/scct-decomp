// versus_particle_emitter_trail.cpp -- UObject virtual slot 16 as ParticleEmitter and
// TrailEmitter override it
#include "versus_build.h"
#include "versus_particle_emitter_natives.h"

// UTrailEmitter::VirtualSlot16
// Runs the parent class's handler, raises unk_3e8 to at least 3 and rebuilds the emitter.
void UTrailEmitter::VirtualSlot16()
{
    UParticleEmitter::VirtualSlot16();
    unk_3e8 = Max(3, unk_3e8);
    FreeParticles();
    VirtualSlot22(MaxParticles);
}

// UParticleEmitter::VirtualSlot16
// Rebuilds the emitter through virtual slots 23 and 22 when MaxParticles no longer equals the
// number of Particles, or when ResetAfterChange is set.
void UParticleEmitter::VirtualSlot16()
{
    if (Particles.ArrayNum != MaxParticles || ResetAfterChange) {
        FreeParticles();
        VirtualSlot22(MaxParticles);
    }
}
