// load_map_users.cpp -- callers of ~FString and UObject::IsProbing, built without /GL
//
// They keep the ordinary convention that way. Context for the link of LoadMap, never a unit.
#include "load_map_layout.h"

// Scaffolding for the link, not part of the units.
INT GAfterCache;

void Escape(const void *);

UBOOL Driver_LoadMapUsers(UObject *Object, const FName &Name)
{
    FString Text;
    Escape(&Text);
    Escape(&GAfterCache);
    return Object->IsProbing(Name);
}
