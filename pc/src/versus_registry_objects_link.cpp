// versus_registry_objects_link.cpp -- how an array of registered classes ends, linked in as
// context
//
// The bodies follow the units versus-vd-1f800 and versus-vd-1f0f0. Never a unit of its own;
// noinline stands for the callers this link does not have.
#include "versus_registry_objects.h"

// TArray<FRegistryObjectInfo>::Remove
template <> __declspec(noinline) void TInfoArray<FRegistryObjectInfo>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~FRegistryObjectInfo();
    FArray::Remove(Index, Count, sizeof(FRegistryObjectInfo));
}

// TArray<FRegistryObjectInfo>::~TArray
template <> __declspec(noinline) TInfoArray<FRegistryObjectInfo>::~TInfoArray()
{
    Remove(0, ArrayNum);
}

extern TInfoArray<FRegistryObjectInfo> GObjDrivers;
void CacheDrivers(UBOOL bForceRefresh);

inline void *operator new(unsigned int, TInfoArray<FRegistryObjectInfo> &Array)
{
    INT Index = Array.Add(1, sizeof(FRegistryObjectInfo));
    return &Array(Index);
}

// FRegistryObjectInfo::FRegistryObjectInfo
__declspec(noinline) FRegistryObjectInfo::FRegistryObjectInfo(const FRegistryObjectInfo &Other)
    : Object(Other.Object), Class(Other.Class), MetaClass(Other.MetaClass),
      Description(Other.Description), Autodetect(Other.Autodetect)
{
}

// UObject::GetRegistryObjects
__declspec(noinline) void GetRegistryObjects(TInfoArray<FRegistryObjectInfo> &Results,
    UClass *Class, UClass *MetaClass, UBOOL bForceRefresh)
{
    CacheDrivers(bForceRefresh);
    const TCHAR *ClassName = Class->GetName();
    // FAKEMATCH: the original is MetaClass->GetPathName(). The two variables only keep the link
    // from expanding the call, which it does for literal arguments.
    UObject *StopOuter = 0;
    TCHAR *Buffer = 0;
    const TCHAR *MetaClassName = MetaClass ? MetaClass->GetPathName(StopOuter, Buffer) : L"";
    for (INT i = 0; i < GObjDrivers.Num(); i++)
        if (appStricmp(*GObjDrivers(i).Class, ClassName) == 0
            && appStricmp(*GObjDrivers(i).MetaClass, MetaClassName) == 0)
            new (Results) FRegistryObjectInfo(GObjDrivers(i));
}

// Scaffolding for the link: callers like those of the unit
void Driver_RegistryObjects(TInfoArray<FRegistryObjectInfo> *Results, UClass *Class)
{
    GetRegistryObjects(Results[0], Class, Class, 0);
    GetRegistryObjects(Results[1], Class, 0, 1);
}
