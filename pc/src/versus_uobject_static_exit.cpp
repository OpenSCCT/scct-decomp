// versus_uobject_static_exit.cpp -- the object system's shutdown
#include "versus_object_iterator.h"

#include "versus_object_arrays.h"
#include "versus_object_globals.h"

// Set once the native objects may go too.

inline void RemoveFromRoot(UObject *Object)
{
    TObjectArrays::Root.RemoveItem(Object);
}

// UObject::StaticExit
__declspec(noinline) void StaticExit()
{
    RemoveFromRoot(UObject::GObjTransientPkg);

    // Nothing is reachable any more, not even the names.
    FObjectIterator It;
    for (; It; ++It)
        It->ObjectFlags |= RF_Unreachable | RF_TagGarbage;
    for (INT i = 0; i < FName::Names.Num(); i++)
        if (FName::Names(i))
            FName::Names(i)->Flags |= RF_Unreachable;
    GPurgeNativeObjects = 1;
    TObjectArrays::PurgeGarbage();

    TObjectArrays::Objects.Clear();
    TObjectArrays::Loaded.Clear();
    TObjectArrays::Available.Clear();
    TObjectArrays::Loaders.Clear();
    TObjectArrays::Root.Clear();
    TObjectArrays::Preferences.Clear();
    TObjectArrays::Registry.Clear();
    TObjectArrays::bInitialized = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_StaticExit()
{
    StaticExit();
    StaticExit();
}
