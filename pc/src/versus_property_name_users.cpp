// versus_property_name_users.cpp -- an ordinary caller of the destructor of a name array, as context
//
// Compiled without /GL, never a unit. Retail reaches TArray<FName>::~TArray from ordinary objects
// too, which keeps the array in ecx, the way the class passes it.
#include "versus_property_core.h"

// Scaffolding for the link, not part of any unit.
void DestroyNames(TArray<FName> *Names)
{
    Names->~TArray();
}
