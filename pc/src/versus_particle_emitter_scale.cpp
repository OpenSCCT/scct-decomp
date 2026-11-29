// versus_particle_emitter_scale.cpp -- ParticleEmitter virtual slot 25, which scales an
// emitter's sizes
#include "versus_build.h"
#include "versus_particle_emitter_natives.h"

// UParticleEmitter::VirtualSlot25
// Multiplies three groups of six floats, the three floats at unk_84 and the two at unk_19c
// by Scale.
void UParticleEmitter::VirtualSlot25(FLOAT Scale)
{
    unk_168[0] *= Scale;
    unk_168[1] *= Scale;
    unk_168[2] *= Scale;
    unk_168[3] *= Scale;
    unk_168[4] *= Scale;
    unk_168[5] *= Scale;
    unk_294[0] *= Scale;
    unk_294[1] *= Scale;
    unk_294[2] *= Scale;
    unk_294[3] *= Scale;
    unk_294[4] *= Scale;
    unk_294[5] *= Scale;
    unk_32c[0] *= Scale;
    unk_32c[1] *= Scale;
    unk_32c[2] *= Scale;
    unk_32c[3] *= Scale;
    unk_32c[4] *= Scale;
    unk_32c[5] *= Scale;
    unk_84 *= Scale;
    unk_88 *= Scale;
    unk_8c *= Scale;
    unk_19c *= Scale;
    unk_1a0 *= Scale;
}
