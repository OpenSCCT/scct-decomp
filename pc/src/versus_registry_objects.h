// versus_registry_objects.h -- the classes packages register, as the configuration window asks
// for them
#ifndef VERSUS_REGISTRY_OBJECTS_H
#define VERSUS_REGISTRY_OBJECTS_H

#include "versus_property_items.h"

#include "versus_core_registry_object_info.h"

void GetRegistryObjects(TArray<FRegistryObjectInfo> &Results, UClass *Class,
    UClass *MetaClass, UBOOL bForceRefresh);

#endif
