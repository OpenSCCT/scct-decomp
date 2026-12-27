// actor_turning.h -- what AActor::physicsRotation and its callees read (Versus)
//
// Member names and offsets come from the script class index.
#ifndef VERSUS_ACTOR_ACTOR_TURNING_H
#define VERSUS_ACTOR_ACTOR_TURNING_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "actor.h"
#include "../script/frame.h"

inline INT appTrunc(FLOAT Value) { return (INT)Value; }

class UFunction;
class UPrimitive;
class UMaterial;
class ULevel;

struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UPrimitive   *Primitive;
    FLOAT         Time;
    INT           Item;
    UMaterial    *Material;
    INT           unk_30;
    UBOOL         bNonBlocking;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bUnused = 0);
};

#endif
