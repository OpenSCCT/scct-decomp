// versus_particle_emitter_cleanup.cpp -- ParticleEmitter virtual slot 23, which frees an
// emitter's element array
#include "versus_build.h"
#include "versus_particle_emitter_natives.h"
#include "versus_malloc.h"
#include "versus_render_globals.h"

// A running total of the elements all emitters hold; the name is a placeholder.

// UParticleEmitter::FreeParticles
// Takes the array's elements off the running total, frees the array and clears ActiveParticles and
// Initialized.
void UParticleEmitter::FreeParticles()
{
    GActiveParticleMemory -= Particles.ArrayNum;
    Particles.ArrayNum = 0;
    if (Particles.Data) {
        GMalloc->Free(Particles.Data);
        Particles.Data = 0;
    }
    ActiveParticles = 0;
    Particles.ArrayMax = 0;
    Initialized = 0;
}
