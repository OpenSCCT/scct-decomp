// versus_registry_objects_link.cpp -- how an array of registered classes ends, linked in as
// context
//
// The bodies follow the units versus-vd-1f800 and versus-vd-1f0f0. Never a unit of its own;
// noinline stands for the callers this link does not have.
#include "versus_registry_objects.h"

extern TArray<FRegistryObjectInfo> GObjDrivers;
void CacheDrivers(UBOOL bForceRefresh);

inline void *operator new(unsigned int, TArray<FRegistryObjectInfo> &Array)
{
    INT Index = Array.Add();
    return &Array(Index);
}

// FRegistryObjectInfo::FRegistryObjectInfo
__declspec(noinline) FRegistryObjectInfo::FRegistryObjectInfo(const FRegistryObjectInfo &Other)
    : Object(Other.Object), Class(Other.Class), MetaClass(Other.MetaClass),
      Description(Other.Description), Autodetect(Other.Autodetect)
{
}

// UObject::GetRegistryObjects
__declspec(noinline) void GetRegistryObjects(TArray<FRegistryObjectInfo> &Results,
    UClass *Class, UClass *MetaClass, UBOOL bForceRefresh)
{
    CacheDrivers(bForceRefresh);
    const TCHAR *ClassName = Class->GetName();
    const TCHAR *MetaClassName = MetaClass ? MetaClass->GetPathName() : L"";
    for (INT i = 0; i < GObjDrivers.Num(); i++)
        if (appStricmp(*GObjDrivers(i).Class, ClassName) == 0
            && appStricmp(*GObjDrivers(i).MetaClass, MetaClassName) == 0)
            new (Results) FRegistryObjectInfo(GObjDrivers(i));
}

// Scaffolding for the link: callers like those of the unit
void Driver_RegistryObjects(TArray<FRegistryObjectInfo> *Results, UClass *Class)
{
    GetRegistryObjects(Results[0], Class, Class, 0);
    GetRegistryObjects(Results[1], Class, 0, 1);
}
