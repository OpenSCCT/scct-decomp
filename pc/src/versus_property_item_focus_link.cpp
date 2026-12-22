// versus_property_item_focus_link.cpp -- what FPropertyItem::OnItemSetFocus calls, linked in as
// context
//
// The bodies follow the units object-get-registry-objects, versus-vd-1f0f0 and versus-vd-1ef20.
// Never a unit of its own; noinline stands for the callers this link does not have.
#include "versus_property_item_focus.h"

extern TArray<FRegistryObjectInfo> GObjDrivers;            // 0x10cc9ebc
void CacheDrivers(UBOOL bForceRefresh);

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

// GetRegistryObjects
__declspec(noinline) void GetRegistryObjects(TArray<FRegistryObjectInfo> &Results, UClass *Class,
    UClass *MetaClass, UBOOL bForceRefresh)
{
    CacheDrivers(bForceRefresh);
    const TCHAR *ClassName = Class->GetName();
    const TCHAR *MetaClassName = MetaClass ? MetaClass->GetPathName() : L"";
    for (INT i = 0; i < GObjDrivers.Num(); i++)
        if (appStricmp(*GObjDrivers(i).Class, ClassName) == 0
            && appStricmp(*GObjDrivers(i).MetaClass, MetaClassName) == 0)
            new(Results) FRegistryObjectInfo(GObjDrivers(i));
}

// TArray<FRegistryObjectInfo>::~TArray
template <> __declspec(noinline) TArray<FRegistryObjectInfo>::~TArray()
{
    Remove(0, ArrayNum);
}

// TArray<FName>::~TArray
template <> __declspec(noinline) TArray<FName>::~TArray()
{
    Remove(0, ArrayNum);
}
