// array_release_users.cpp -- an ordinary caller of FArray's destructor, as context
//
// Never a unit.
#include "containers.h"

// Scaffolding for the link, not part of the units.
void ReleaseArray(FArray *Array)
{
    Array->~FArray();
}
