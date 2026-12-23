// versus_core_registry_object_info.h -- one class that a package registers in its .int file
#ifndef VERSUS_CORE_REGISTRY_OBJECT_INFO_H
#define VERSUS_CORE_REGISTRY_OBJECT_INFO_H

// 0x3c bytes. The includer brings FString. The member names are guesses from the keys of the files.
struct FRegistryObjectInfo {
    FString Object;
    FString Class;
    FString MetaClass;
    FString Description;
    FString Autodetect;

    FRegistryObjectInfo();
    FRegistryObjectInfo(const FRegistryObjectInfo &Other);
    ~FRegistryObjectInfo();
};

#endif
