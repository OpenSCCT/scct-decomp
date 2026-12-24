// triggers.h -- ATrigger
#ifndef CAMPAIGN_ACTOR_TRIGGERS_H
#define CAMPAIGN_ACTOR_TRIGGERS_H

#include "triggers_base.h"

class UClass;
class AActor;

enum ETriggerType {
    TT_PlayerProximity,
    TT_PawnProximity,
    TT_ClassProximity,
    TT_AnyProximity,
    TT_Shoot,
};

// Engine.Trigger: 0x2e8 bytes, 166 virtual functions
class ATrigger : public ATriggers {
public:
    BYTE TriggerType;  // ETriggerType
    FStringNoInit Message;
    DWORD bTriggerOnceOnly : 1;
    DWORD bInitiallyActive : 1;
    UClass *ClassProximityType;  // class<Engine.Actor>
    FLOAT RepeatTriggerTime;
    FLOAT ReTriggerDelay;
    FLOAT TriggerTime;
    FLOAT DamageThreshold;
    AActor *TriggerActor;
    AActor *TriggerActor2;
    DWORD bSavedInitialCollision : 1;
    DWORD bSavedInitialActive : 1;

    virtual ~ATrigger() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(ATrigger, L"Engine")
};

#endif // CAMPAIGN_ACTOR_TRIGGERS_H
