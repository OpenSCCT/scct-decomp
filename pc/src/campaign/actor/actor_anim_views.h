// actor_anim_views.h -- a method of AActor about animation that actor.h does not have yet
#ifndef CAMPAIGN_ACTOR_ACTOR_ANIM_VIEWS_H
#define CAMPAIGN_ACTOR_ACTOR_ANIM_VIEWS_H

#include "actor.h"

// VIEW: part of AActor, to be joined with actor.h. The name is that of the native.
class AActorPauseAnim : public AActor {
public:
    void PauseAnim(INT Channel, UBOOL bPause);      // 0x1824b0
};

#endif // CAMPAIGN_ACTOR_ACTOR_ANIM_VIEWS_H
