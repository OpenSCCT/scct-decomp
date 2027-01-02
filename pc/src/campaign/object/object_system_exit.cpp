// object_system_exit.cpp -- the end of the object system
#include "../core/map_template.h"
#include "../core/preferences_info.h"
#include "class.h"
#include "name.h"
#include "object_iterator.h"
#include "registry_object_info.h"

// The list of package files has the tag of a list of objects.
// VIEW: part of the tags in core/containers.h
DECLARE_ARRAY_TAG(ULinkerLoad *, L"FArray::UObject*")

extern UBOOL GPurgeNativeObjects;                           // 0x11232818, name invented
extern TArray<FPreferencesInfo> GObjPreferences;            // 0x113120c0, name invented
extern TArray<FRegistryObjectInfo> GObjRegistryObjects;     // 0x113120cc, name invented
extern TMap<FName, FName> *GObjPackageRemap;                // 0x1130dfdc, name of Versus

// UObject::StaticExit (0x3dff30): marks every object and every name as garbage, destroys all of it and frees the lists
void UObject::StaticExit()
{
    UObject *Package = GObjTransientPkg;
    GObjRoot.RemoveItem(Package);
    for (FObjectIterator It(UObject::StaticClass()); It; ++It)
        (*It)->SetFlags(RF_Unreachable | RF_TagGarbage);
    for (INT i = 0; i < FName::Names.Num(); i++)
        if (FName::Names(i))
            FName::Names(i)->Flags |= RF_Unreachable;
    GPurgeNativeObjects = 1;
    PurgeGarbage();
    GObjObjects.Empty();
    GObjLoaded.Empty();
    GObjObjects.Empty();
    GObjAvailable.Empty();
    GObjLoaders.Empty();
    GObjRoot.Empty();
    GObjRegistrants.Empty();
    GObjPreferences.Empty();
    GObjRegistryObjects.Empty();
    delete GObjPackageRemap;
    GObjInitialized = 0;
}
