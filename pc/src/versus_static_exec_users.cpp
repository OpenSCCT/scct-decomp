// versus_static_exec_users.cpp -- an ordinary caller of UObject::IsA, linked in as context
//
// Compiled without /GL. Retail has such callers too, and one is enough to hold the function to
// the ordinary member convention when everything else is generated at link time.
#include "versus_static_exec.h"

// UseIsA
UBOOL UseIsA(UObject *Object, UClass *Type)
{
    return Object->IsA(Type);
}
