// input_axis_properties.h -- the cached list of a class's input properties
#ifndef VERSUS_INPUT_INPUT_AXIS_PROPERTIES_H
#define VERSUS_INPUT_INPUT_AXIS_PROPERTIES_H

#include "input_bindings.h"
#include "../core/mem_cache.h"

typedef unsigned __int64 QWORD;

enum { CID_InputProperties = 0x1f };    // name invented; the kind in the low byte of a cache id

// The cached block: how many properties, then the properties.
struct FInputPropertyList {
    INT Count;
    UProperty *Properties[1];
};

FInputPropertyList *GetInputProperties(UClass *Class, FMemCache::FCacheItem *&Item);

#endif
