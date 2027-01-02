// ai_zone_removal.h -- how an actor leaves a zone of the computer players
#ifndef CAMPAIGN_ACTOR_AI_ZONE_REMOVAL_H
#define CAMPAIGN_ACTOR_AI_ZONE_REMOVAL_H

#include "actor.h"

// VIEW: part of AEAIZone. The name is invented: game/pawn/ai_pawn_state.cpp calls the same function RemovePawn.
class AEAIZoneRemoval : public AActor {
public:
    void RemoveActor(AActor *Actor);                // 0x9aef0
};

#endif // CAMPAIGN_ACTOR_AI_ZONE_REMOVAL_H
