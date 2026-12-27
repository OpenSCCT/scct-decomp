// actor_is_brush.h -- AActor::IsBrush in line
#ifndef VERSUS_ACTOR_ACTOR_IS_BRUSH_H
#define VERSUS_ACTOR_ACTOR_IS_BRUSH_H

#include "actor.h"

// Whether the actor is a brush that has its model.
inline UBOOL AActor::IsBrush() const
{
    return Brush && bIsABrush;
}

#endif
