// check_sum.h -- the hooks that compare the state of actors between the two machines of a network game
#ifndef CAMPAIGN_ENGINE_CHECK_SUM_H
#define CAMPAIGN_ENGINE_CHECK_SUM_H

#include "../actor/actor.h"

// Adds a vector of an actor to the check sum. 0x111783c4; the name is invented.
extern void (*const GCheckSumVector)(AActor *Actor, const FVector &Value, INT Option);

#endif // CAMPAIGN_ENGINE_CHECK_SUM_H
