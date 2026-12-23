// object_users.cpp -- a member of UObject that retail also reaches from ordinary callers
//
// Context for a link, never a unit of its own. The program has one copy of UObject::IsA (0x4bc0)
// beside the expanded ones, and that copy keeps the convention of its class. Its address stands
// for the callers that the link cannot change. The name of the pointer is invented.
#include "class_core.h"

typedef UBOOL (UObject::*FClassTest)(UClass *) const;

FClassTest ClassTest = &UObject::IsA;
