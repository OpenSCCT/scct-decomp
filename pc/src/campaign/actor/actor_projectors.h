// actor_projectors.h -- methods of AActor about projectors that actor.h does not have yet
#ifndef CAMPAIGN_ACTOR_ACTOR_PROJECTORS_H
#define CAMPAIGN_ACTOR_ACTOR_PROJECTORS_H

#include "../render/projector_info.h"
#include "actor.h"

class AProjector;

// VIEW: part of UProjectorRenderInfo, to be joined with render/projector_info.h. AddReference has its name in Versus.
class UProjectorRenderReferences : public UProjectorRenderInfo {
public:
    UProjectorRenderInfo *AddReference()
    {
        RefCount++;
        return this;
    }
    void RemoveReference()
    {
        if (--RefCount == 0)
            delete this;
    }
};

// VIEW: part of AActor, to be joined with actor.h. AttachProjector has its name in Versus.
class AActorProjectors : public AActor {
public:
    void DetachProjector(AProjector *Projector);    // 0x181af0
    void AttachProjector(AProjector *Projector);    // 0x181ba0
};

#endif // CAMPAIGN_ACTOR_ACTOR_PROJECTORS_H
