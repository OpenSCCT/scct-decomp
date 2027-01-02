// registry_object_info.h -- one line the packages register for a class of the program
//
// FObjectConfigItem::SetProperty 0x1fab0 shows the size and the first member. The names are those of Versus.
#ifndef CAMPAIGN_OBJECT_REGISTRY_OBJECT_INFO_H
#define CAMPAIGN_OBJECT_REGISTRY_OBJECT_INFO_H

#include "../core/containers.h"

struct FRegistryObjectInfo {
    FString Object;
    FString Class;
    FString MetaClass;
    FString Description;
    FString Autodetect;
};

#endif // CAMPAIGN_OBJECT_REGISTRY_OBJECT_INFO_H
