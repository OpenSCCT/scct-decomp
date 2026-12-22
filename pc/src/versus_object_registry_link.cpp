// versus_object_registry_link.cpp -- the registry entries' copies and destructors, as context
//
// The bodies follow the units versus-vd-6200, versus-vd-6260, versus-vd-1e810 and the array's at
// 0x1f0b0. Never a unit of its own; noinline stands for the callers this link does not have.

#include "versus_object_registry.h"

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
