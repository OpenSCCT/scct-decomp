#ifndef VERSUS_CORE_GLOBAL_TEMP_OBJECTS_H
#define VERSUS_CORE_GLOBAL_TEMP_OBJECTS_H

#if !defined(VERSUS_OBJECT_NATIVE_CLASS_TYPES_H) && !defined(VERSUS_GAME_PAWN_PAWN_ACTION_EVENTS_H)
#include "../build.h"
#include "../object/object_unmerged.h"
#endif

#if !defined(UNREAL_CONTAINERS_H) && !defined(VERSUS_CORE_OWNING_ARRAYS_H) && !defined(VERSUS_ENGINE_STATS_ARRAYS_H)
#include "arrays.h"
#endif

class UGlobalTempObjects : public UObject {
public:
    virtual ~UGlobalTempObjects();
    TArray<UObject **> GlobalObjectPtrs;
    void AddReference(UObject **Ref);
};

#endif
