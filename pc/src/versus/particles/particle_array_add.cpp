// particle_array_add.cpp -- growing an emitter's array of particles
#include "../build.h"
#include "../core/memory_allocator.h"
#include "particle_records.h"
#include "../core/simple_array_add.h"
#include "../core/simple_array.h"

// TSArray::Add. Too many callers in retail to be inlined; noinline stands for them.
template <> __declspec(noinline) INT TSArray<FParticle>::Add(INT Count)
{
    return FSArray::Add(Count, sizeof(FParticle));
}

// Scaffolding for the link, not part of the unit.
void Driver_ParticleAdd(TSArray<FParticle> *Array, INT *Values)
{
    Values[0] = Array->Add(Values[1]);
    Values[3] = Array[1].Add(Values[4]);
}
