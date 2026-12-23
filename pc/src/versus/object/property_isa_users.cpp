// property_isa_users.cpp -- an ordinary caller of UObject::IsA, linked in as context
//
// Compiled without /GL. Retail calls IsA from such code too, and one caller is enough to hold it to
// the ordinary member convention.
#include "property_classes.h"

UBOOL IsKindOf(const UObject *Object, UClass *Base)
{
    return Object->IsA(Base);
}
