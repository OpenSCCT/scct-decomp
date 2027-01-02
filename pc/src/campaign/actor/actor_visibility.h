// actor_visibility.h -- a method of AActor about light that actor.h does not have yet
#ifndef CAMPAIGN_ACTOR_ACTOR_VISIBILITY_H
#define CAMPAIGN_ACTOR_ACTOR_VISIBILITY_H

#include "actor.h"

// VIEW: part of AActor, to be joined with actor.h. The name is invented.
class AActorVisibility : public AActor {
public:
    FLOAT GetPointLuminosity(const FVector &Point, TArray<AActor *> &Lights, FColor &LightColor);   // slot 121
};

#endif // CAMPAIGN_ACTOR_ACTOR_VISIBILITY_H
