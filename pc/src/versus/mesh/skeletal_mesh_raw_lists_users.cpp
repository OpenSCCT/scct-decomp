// skeletal_mesh_raw_lists_users.cpp -- ordinary callers for the array destructors
//
// Compiled without link-time code generation, as other retail objects that destroy these arrays
// are, so both destructors keep their ordinary convention.
#include "../core/containers.h"

// Scaffolding for the link, not part of any unit.
void DestroyArrays(FArray *Array, TArray<int> *Integers)
{
    Array->~FArray();
    Integers->~TArray();
}
void (*GRawListsDestroyArrays)(FArray *, TArray<int> *) = &DestroyArrays;
