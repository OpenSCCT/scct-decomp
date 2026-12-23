// event_parms.h -- what a caller passes to an event of the engine that it calls itself
#ifndef VERSUS_ACTOR_EVENT_PARMS_H
#define VERSUS_ACTOR_EVENT_PARMS_H

#include "../math/core_math.h"

class AActor;
class APawn;

// Engine.Controller.PawnTakeDamage
struct APlayerController_eventPawnTakeDamage_Parms {
    INT Damage;
    APawn *InstigatedBy;
    FVector HitLocation;
    FVector Momentum;
    DWORD DamageType;
    INT PillTag;
    INT PercentDamageRefillable;
};

// Engine.Actor.EncroachingOn
struct AActor_eventEncroachingOn_Parms {
    AActor *Other;
    UBOOL ReturnValue;
};

#endif
