// mesh_instance_slots.h -- the functions of UMeshInstance about the end of an animation
//
// The names are those of Versus.
#ifndef CAMPAIGN_ACTOR_MESH_INSTANCE_SLOTS_H
#define CAMPAIGN_ACTOR_MESH_INSTANCE_SLOTS_H

#include "actor_ticks.h"

// VIEW: part of UMeshInstance, to be joined with mesh/skeletal_mesh.h.
class UMeshInstanceSlots {
public:
    TEN_SLOTS(VirtualSlot0)
    TEN_SLOTS(VirtualSlot1)
    TEN_SLOTS(VirtualSlot2)
    TEN_SLOTS(VirtualSlot3)
    TEN_SLOTS(VirtualSlot4)
    TEN_SLOTS(VirtualSlot5)
    virtual void VirtualSlot60();
    virtual UBOOL IsAnimLooping(INT Channel);           // 61
    virtual void VirtualSlot62();
    virtual UBOOL IsAnimPastLastFrame(INT Channel);     // 63
    virtual void AnimStopLooping(INT Channel);          // 64
};

#endif // CAMPAIGN_ACTOR_MESH_INSTANCE_SLOTS_H
