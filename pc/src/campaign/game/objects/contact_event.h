// contact_event.h -- what the physics tells an actor about a new contact point
#ifndef CAMPAIGN_GAME_OBJECTS_CONTACT_EVENT_H
#define CAMPAIGN_GAME_OBJECTS_CONTACT_EVENT_H

#include "../../actor/actor.h"

// The object the physics keeps for an actor. Only the way back to the actor is known.
struct FContactOwner {
    BYTE unk_0[8];
    AActor *Actor;  // 0x8
};

// One of the two bodies that touch.
struct FContactBody {
    FContactOwner *Owner;  // 0x0
};

// The names of the members are invented.
class hkContactPointAddedEvent {
public:
    BYTE unk_0[8];
    FContactBody *First;   // 0x8
    FContactBody *Second;  // 0xc
    BYTE unk_10[4];
    const FLOAT *Point;    // 0x14, three numbers in the units of the physics
    BYTE unk_18[4];
    FLOAT Speed;           // 0x1c
};

#endif // CAMPAIGN_GAME_OBJECTS_CONTACT_EVENT_H
