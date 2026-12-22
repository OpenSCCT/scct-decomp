// versus_sbase_shotgun_pellets_users.cpp -- a user of UObject::IsA, linked in as context
//
// Compiled without /GL, so the link holds IsA to its ordinary convention. Never a unit.
#include "versus_sbase_defense_layout.h"

// name invented
UBOOL IsAUser(UObject *Object, UClass *Base)
{
    return Object->IsA(Base);
}
