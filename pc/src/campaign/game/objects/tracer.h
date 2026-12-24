// tracer.h -- AETracer
#ifndef CAMPAIGN_GAME_OBJECTS_TRACER_H
#define CAMPAIGN_GAME_OBJECTS_TRACER_H

#include "../../actor/actor.h"

// EchelonIngredient.ETracer: 0x2b4 bytes, 166 virtual functions
class AETracer : public AActor {
public:

    virtual ~AETracer() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void performPhysics(FLOAT DeltaSeconds);

    DECLARE_LAZY_CLASS_IN(AETracer, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_TRACER_H
