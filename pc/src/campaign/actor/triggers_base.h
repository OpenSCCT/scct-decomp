// triggers_base.h -- ATriggers
#ifndef CAMPAIGN_ACTOR_TRIGGERS_BASE_H
#define CAMPAIGN_ACTOR_TRIGGERS_BASE_H

#include "actor.h"

// Engine.Triggers: 0x2b4 bytes, 166 virtual functions
class ATriggers : public AActor {
public:

    virtual ~ATriggers() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(ATriggers, L"Engine")
};

#endif // CAMPAIGN_ACTOR_TRIGGERS_BASE_H
