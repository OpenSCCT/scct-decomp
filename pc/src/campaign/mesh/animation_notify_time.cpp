// animation_notify_time.cpp -- when a notification of an animation comes
#include "skeletal_views.h"

// FAKEMATCH: no switch: retail has this function without optimization and the rest of the object with it.
#pragma optimize("", off)

// GetNotifyTime: the frame of a notification. An animation that runs backward counts from its end. The name is invented.
FLOAT GetNotifyTime(UMeshInstance *Instance, void *Animation, INT Index, FAnimChannel *Channel)
{
    FLOAT Time = Instance->GetAnimNotifyTime(Animation, Index);
    if (Channel->bBackward)
        Time = Channel->AnimLast - Time;
    return Time;
}

#pragma optimize("", on)
