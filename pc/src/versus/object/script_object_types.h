// script_object_types.h -- names, objects, fields and classes, as the actor headers need them
#ifndef VERSUS_OBJECT_SCRIPT_OBJECT_TYPES_H
#define VERSUS_OBJECT_SCRIPT_OBJECT_TYPES_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "field.h"
#include "../script/frame.h"
#include "uclass.h"

struct FPointRegion {
    class AZoneInfo *Zone;
    INT iLeaf;
    INT ZoneNumber;
};

class FArchive;
class FOutputDevice;
class UFunction;
class UProperty;
class UPackageMap;
class UActorChannel;
struct FFrame;
struct FGuid;
struct FPropertyRetirement;

#pragma pack(push, 4)

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.GetIndex() < 300 || ProbeName.GetIndex() >= 364 || !StateFrame
        || (StateFrame->ProbeMask
            & ((unsigned __int64)1 << (ProbeName.GetIndex() - 300)));
}
#pragma pack(pop)

#include "property_core.h"

#endif
