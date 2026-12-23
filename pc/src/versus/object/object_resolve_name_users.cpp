// object_resolve_name_users.cpp -- callers of UObject::ResolveName, linked in as context

#include "objects.h"

// Scaffolding for the link, not part of any unit.
UBOOL Driver_CallResolveName(UObject *O, const TCHAR *A, TCHAR *B)
{
    return UObject::ResolveName(O, A, B, 0, 1);
}
