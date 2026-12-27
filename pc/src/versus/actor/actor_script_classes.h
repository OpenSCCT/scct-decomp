// actor_script_classes.h -- the engine actor classes with every script member named.
//
// Member names, types and offsets come from the retail script packages; the slots are the ones the
// retail virtual function tables hold. unk_ ranges have no script declaration.
#ifndef VERSUS_ACTOR_ACTOR_SCRIPT_CLASSES_H
#define VERSUS_ACTOR_ACTOR_SCRIPT_CLASSES_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../object/field.h"
#include "actor_types.h"
#include "../script/frame.h"
#include "../object/uclass.h"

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

#include "../object/property_core.h"
#include "controller.h"
#include "mover.h"
#include "inventory.h"
#include "info.h"

#endif
