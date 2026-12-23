// array_release_users.cpp -- an ordinary caller of FArray's destructor, as context
//
// Never a unit. Compiled without /GL. Retail's other objects call this destructor as well, which
// leaves the object in ecx, where the exception clean-up of the linked units passes it.
#include "containers.h"

// Scaffolding for the link, not part of any unit.
void ReleaseArray(FArray *Array)
{
    Array->~FArray();
}
