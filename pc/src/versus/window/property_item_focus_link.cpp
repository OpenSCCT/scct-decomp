// property_item_focus_link.cpp -- what FPropertyItem::OnItemSetFocus calls, linked in as
// context
#include "property_item_focus.h"

extern TArray<FRegistryObjectInfo> GObjDrivers;
void CacheDrivers(UBOOL bForceRefresh);

// operator new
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
template <> __declspec(noinline) inline TArray<FRegistryObjectInfo>::~TArray()
{
    Remove(0, ArrayNum);
}

// TArray<FName>::~TArray
template <> __declspec(noinline) inline TArray<FName>::~TArray()
{
    Remove(0, ArrayNum);
}
