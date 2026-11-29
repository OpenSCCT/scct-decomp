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
    VirtualSlot23();
    VirtualSlot22(unk_150);
}

// UParticleEmitter::VirtualSlot16
// Rebuilds the emitter through virtual slots 23 and 22 when its count no longer equals the
// size of the array at unk_3a4, or when unk_1e0_7 is set.
void UParticleEmitter::VirtualSlot16()
{
    if (unk_3a4.ArrayNum != unk_150 || unk_1e0_7) {
        VirtualSlot23();
        VirtualSlot22(unk_150);
    }
}
