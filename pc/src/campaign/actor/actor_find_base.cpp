// actor_find_base.cpp -- AActor::FindBase
#include "../level/check_result.h"
#include "../level/level.h"
#include "actor.h"

// AActor::FindBase: stands the actor on what lies within eight units below it. The name is that of the native function
// that calls it.
void AActor::FindBase()
{
    FCheckResult Hit(1.0f);
    GetLevel()->SingleLineCheck(Hit, this, Location - FVector(0, 0, 8), Location, 0x17, GetCylinderExtent());
    if (Base != Hit.Actor) {
        SetBase(Hit.Actor, Hit.Normal, 1);
    }
}
