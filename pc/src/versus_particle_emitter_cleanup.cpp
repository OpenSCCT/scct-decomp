// versus_particle_emitter_cleanup.cpp -- ParticleEmitter virtual slot 23, which frees an
// emitter's element array
#include "versus_build.h"
#include "versus_particle_emitter_natives.h"
#include "versus_malloc.h"

// A running total of the elements all emitters hold; the name is a placeholder.
extern INT GUnnamedCount_c92414;

// UParticleEmitter::VirtualSlot23
// Takes the array's elements off the running total, frees the array and clears unk_3b0 and
// unk_1e4_2.
void UParticleEmitter::VirtualSlot23()
{
    GUnnamedCount_c92414 -= unk_3a4.ArrayNum;
    unk_3a4.ArrayNum = 0;
    if (unk_3a4.Data) {
        GMalloc->Free(unk_3a4.Data);
        unk_3a4.Data = 0;
    }
    unk_3b0 = 0;
    unk_3a4.ArrayMax = 0;
    unk_1e4_2 = 0;
}
