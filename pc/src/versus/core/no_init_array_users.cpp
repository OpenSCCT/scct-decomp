// no_init_array_users.cpp -- an ordinary caller for the integer array members of script
// classes
//
// Compiled without link-time code generation, as other retail objects that destroy these arrays
// are, so the destructor keeps its ordinary convention.
#include "containers.h"

// Scaffolding for the link, not part of any unit.
void DestroyIntegers(TArrayNoInit<int> *Integers)
{
    Integers->~TArrayNoInit();
}
void (*GNoInitDestroyIntegers)(TArrayNoInit<int> *) = &DestroyIntegers;
