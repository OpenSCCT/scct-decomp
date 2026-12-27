// impact_replication.h -- Engine.Actor with bHidden named, for the impact replication lists.
#ifndef VERSUS_GAME_REPLICATION_IMPACT_REPLICATION_H
#define VERSUS_GAME_REPLICATION_IMPACT_REPLICATION_H

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../math/core_math.h"
#include "../../core/containers.h"
#include "../../core/unknown.h"
#include "../../object/field_hash.h"
#include "../../core/name.h"
#include "../../core/output_device.h"
#include "../../object/field.h"
#include "../../actor/placed_actors.h"
#include "../../actor/projectors.h"
#include "../../script/frame.h"
#include "../../object/uclass.h"

// The declarations down to UClass repeat game/pawn/pawn_action_events.h, which this header cannot
// include: its AActor leaves bit 12 of the flags at +0x2e8 unnamed. Engine.Actor.bHidden is that
// bit: both replication lists test it and then look the property up by NAME_bHidden.
#ifndef VERSUS_CORE_NAME_INCLUDES_H

#endif

class UFunction;
class AController;
struct FGuid;

struct FPropertyRetirement;
class UPackageMap;
class UActorChannel;
class UProperty;

#include "../../object/property_core.h"
#include "../../actor/net_role.h"

template<class T> inline T *FindObjectFast(UObject *Outer, FName Package, FName Group, FName Name,
                                           UBOOL ExactClass)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), Outer, Package, Group, Name,
                                          ExactClass);
}

template<class T> inline UBOOL NEQ(T A, T B, UPackageMap *, UActorChannel *)
{
    return A != B;
}

#define DOREP(Class, Field) \
    if (NEQ(Field, ((Class *)Recent)->Field, Map, Channel)) { \
        static UProperty *Property_##Field = FindObjectFast<UProperty>( \
            Class::StaticClass(), NAME_None, NAME_None, NAME_##Field, 0); \
        *Ptr++ = Property_##Field->RepIndex; \
    }

#endif
