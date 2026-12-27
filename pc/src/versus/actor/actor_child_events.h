// actor_child_events.h -- AActor::eventGainedChild and eventLostChild in line
#ifndef VERSUS_ACTOR_ACTOR_CHILD_EVENTS_H
#define VERSUS_ACTOR_ACTOR_CHILD_EVENTS_H

#include "actor.h"

inline void AActor::eventGainedChild(AActor *Other)
{
    if (IsProbing(NAME_GainedChild)) {
        struct {
            AActor *Other;
        } Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_GainedChild), &Parms);
    }
}

inline void AActor::eventLostChild(AActor *Other)
{
    if (IsProbing(NAME_LostChild)) {
        struct {
            AActor *Other;
        } Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_LostChild), &Parms);
    }
}

#endif
