// actor_volume_brush.h -- AActor::IsVolumeBrush in line
#ifndef VERSUS_ACTOR_ACTOR_VOLUME_BRUSH_H
#define VERSUS_ACTOR_ACTOR_VOLUME_BRUSH_H

#include "actor.h"

// Whether the actor is a volume with a brush.
inline UBOOL AActor::IsVolumeBrush() const
{
    return Brush && bIsAVolume;
}

#endif
