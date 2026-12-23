// registry_objects.h -- the classes packages register, as the configuration window asks
// for them
#ifndef VERSUS_OBJECT_REGISTRY_OBJECTS_H
#define VERSUS_OBJECT_REGISTRY_OBJECTS_H

#include "../window/property_items.h"

#include "registry_object_info.h"

void GetRegistryObjects(TArray<FRegistryObjectInfo> &Results, UClass *Class,
    UClass *MetaClass, UBOOL bForceRefresh);

#endif
