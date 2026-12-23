// versus_object_is_a_link.cpp -- UObject::IsA, for its own record and for the links of its callers
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_actor_layout.h"

// UObject::IsA: whether the object is of a class or of one made from it. A class's product of
// primes is divisible by the prime of each class it is made from.
UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_IsA(UObject **Objects, UClass **Classes)
{
    return Objects[0]->IsA(Classes[0]) + Objects[1]->IsA(Classes[1]);
}
