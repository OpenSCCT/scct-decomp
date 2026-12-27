// actor_joined.h -- AActor::IsJoinedTo in line
#ifndef VERSUS_ACTOR_ACTOR_JOINED_H
#define VERSUS_ACTOR_ACTOR_JOINED_H

#include "actor.h"

// Whether this actor stands on Other, however many actors lie between them, or shares its tag.
inline UBOOL AActor::IsJoinedTo(const AActor *Other) const
{
    for (const AActor *Arg = this; Arg; Arg = Arg->Base) {
        if (Arg == Other)
            return 1;
        if (Arg && Other && Arg->JoinedTag == Other->JoinedTag && Arg->JoinedTag)
            return 1;
    }
    return 0;
}

#endif
