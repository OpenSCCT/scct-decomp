// versus_registry_objects.h -- the classes packages register, as the configuration window asks
// for them
#ifndef VERSUS_REGISTRY_OBJECTS_H
#define VERSUS_REGISTRY_OBJECTS_H

#include "versus_property_items.h"

// A class that a package registers. The member names are guesses from the keys of the .int files.
struct FRegistryObjectInfo {
    FString Object;
    FString Class;
    FString MetaClass;
    FString Description;
    FString Autodetect;

    FRegistryObjectInfo(const FRegistryObjectInfo &Other);
    ~FRegistryObjectInfo();
};

// FAKEMATCH: the original is TArray<T>. This copy only declares its destructor and Remove, so that
// they stay out of line as in retail. The name is that of versus_object_registry.h.
template <class T> class TInfoArray : public FArray {
public:
    ~TInfoArray();
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    void Remove(INT Index, INT Count);
};

void GetRegistryObjects(TInfoArray<FRegistryObjectInfo> &Results, UClass *Class,
    UClass *MetaClass, UBOOL bForceRefresh);

#endif
