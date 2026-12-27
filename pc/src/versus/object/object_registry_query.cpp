// object_registry_query.cpp -- the registered classes of one kind

#include "object_registry.h"
#include "../core/name_table.h"
#include "object.h"
#include "uclass.h"

// UObject::GetRegistryObjects
void GetRegistryObjects(TInfoArray<FRegistryObjectInfo> &Results, UClass *Class, UClass *MetaClass,
                        UBOOL bForceRefresh)
{
    CacheDrivers(bForceRefresh);
    const TCHAR *ClassName = Class->GetName();
    const TCHAR *MetaClassName = MetaClass ? MetaClass->GetPathName() : L"";
    for (INT i = 0; i < GObjDrivers.Num(); i++)
        if (appStricmp(*GObjDrivers(i).Class, ClassName) == 0
            && appStricmp(*GObjDrivers(i).MetaClass, MetaClassName) == 0)
            new(Results) FRegistryObjectInfo(GObjDrivers(i));
}

// Scaffolding for the link, not part of the unit.
void Driver_GetRegistryObjects(TInfoArray<FRegistryObjectInfo> *Results, UClass *Class)
{
    GetRegistryObjects(Results[0], Class, Class, 0);
    GetRegistryObjects(Results[1], Class, 0, 1);
}

// The bodies follow the units versus-vd-6200, versus-vd-6260, versus-vd-1e810 and the array's at
// 0x1f0b0. Never a unit of its own; noinline stands for the callers this link does not have.

// The link reads the functions below as context. Other sources record them.

// FPreferencesInfo::FPreferencesInfo
__declspec(noinline) FPreferencesInfo::FPreferencesInfo(const FPreferencesInfo &Other)
    : Caption(Other.Caption), ParentCaption(Other.ParentCaption), Class(Other.Class),
      Category(Other.Category), Immediate(Other.Immediate)
{
}

// FPreferencesInfo::~FPreferencesInfo
__declspec(noinline) FPreferencesInfo::~FPreferencesInfo()
{
}

// FRegistryObjectInfo::FRegistryObjectInfo
__declspec(noinline) FRegistryObjectInfo::FRegistryObjectInfo(const FRegistryObjectInfo &Other)
    : Object(Other.Object), Class(Other.Class), MetaClass(Other.MetaClass),
      Description(Other.Description), Autodetect(Other.Autodetect)
{
}

// TArray<FPreferencesInfo>::Empty
template <> __declspec(noinline) void TInfoArray<FPreferencesInfo>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FPreferencesInfo();
    FArray::Empty(sizeof(FPreferencesInfo), Slack);
}
