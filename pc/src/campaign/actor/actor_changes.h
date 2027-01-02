// actor_changes.h -- methods of AActor about changed actors that actor.h does not have yet
#ifndef CAMPAIGN_ACTOR_ACTOR_CHANGES_H
#define CAMPAIGN_ACTOR_ACTOR_CHANGES_H

#include "actor.h"

// VIEW: part of AActor, to be joined with actor.h. AddChangedActor has the name of its native.
class AActorChanges : public AActor {
public:
    UBOOL IsChangedActor();                         // 0x181fc0
    void AddChangedActor(BYTE NewChangeType);       // 0x181ff0
};

#endif // CAMPAIGN_ACTOR_ACTOR_CHANGES_H
