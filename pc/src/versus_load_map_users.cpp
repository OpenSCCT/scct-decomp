// versus_load_map_users.cpp -- callers of ~FString and UObject::IsProbing, built without /GL
//
// Retail calls both functions from objects that link-time code generation does not see as well.
// They keep the ordinary convention that way. Context for the link of LoadMap,
// never a unit.
#include "versus_load_map_layout.h"

// Scaffolding: the first data behind the cache of versus_load_map_storage.cpp.
INT GAfterCache;

void Escape(const void *);

// Scaffolding for the link, not part of a unit.
UBOOL Driver_LoadMapUsers(UObject *Object, const FName &Name)
{
    FString Text;
    Escape(&Text);
    Escape(&GAfterCache);
    return Object->IsProbing(Name);
}
