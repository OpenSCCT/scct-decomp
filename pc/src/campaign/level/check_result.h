// check_result.h -- FCheckResult, what a collision query found
#ifndef CAMPAIGN_LEVEL_CHECK_RESULT_H
#define CAMPAIGN_LEVEL_CHECK_RESULT_H

#include "../actor/actor.h"

class UMaterial;
class UPrimitive;

// The result of a collision query; a linked list when a query returns several hits.
struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UPrimitive   *Primitive;
    FLOAT         Time;             // 0..1 along the trace
    INT           Item;
    UMaterial    *Material;
    FName         BoneName;

    FCheckResult(FLOAT InTime = 0.0f, FCheckResult *InNext = 0)
        : Next(InNext), Actor(0), Location(0, 0, 0), Normal(0, 0, 0), Primitive(0), Time(InTime), Item(-1),
          Material(0), BoneName(NAME_None) {}
};

#endif // CAMPAIGN_LEVEL_CHECK_RESULT_H
