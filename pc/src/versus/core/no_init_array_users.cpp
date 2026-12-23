// no_init_array_users.cpp -- an ordinary caller for the integer array members of script
// classes
#include "containers.h"

// Scaffolding for the link, not part of the units.
void DestroyIntegers(TArrayNoInit<int> *Integers)
{
    Integers->~TArrayNoInit();
}
void (*GNoInitDestroyIntegers)(TArrayNoInit<int> *) = &DestroyIntegers;
