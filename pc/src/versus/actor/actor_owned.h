// actor_owned.h -- AActor::IsOwnedBy in line
#ifndef VERSUS_ACTOR_ACTOR_OWNED_H
#define VERSUS_ACTOR_ACTOR_OWNED_H

#include "actor.h"

// Whether Other is this actor or an owner of it, however many actors lie between them.
inline UBOOL AActor::IsOwnedBy(const AActor *Other) const
{
    for (const AActor *Arg = this; Arg; Arg = Arg->Owner)
        if (Arg == Other)
            return 1;
    return 0;
}

#endif
