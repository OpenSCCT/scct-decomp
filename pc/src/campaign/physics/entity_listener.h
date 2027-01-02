// entity_listener.h -- UnrealEntityListener, which tells an actor what its bodies in the physics world meet
//
// VIEW: part of UnrealEntityListener, to be joined with physics/havok_bodies.h. That header does not declare what the
// object overrides of hkEntityActivationListener.
#ifndef CAMPAIGN_PHYSICS_ENTITY_LISTENER_H
#define CAMPAIGN_PHYSICS_ENTITY_LISTENER_H

// The library defines the placement new first and without a guard.
#include "../lib/havok/hk_array.h"
#define __PLACEMENT_NEW_INLINE

#include "../actor/actor.h"
#include "../core/memory_allocator.h"
#include "../lib/havok/entity_listener.h"
#include "../lib/havok/rigid_body.h"
#include "../lib/havok/world/world_listeners.h"

// VIEW: part of hkEntity, to be joined with lib/havok/rigid_body.h. The names are invented.
class hkHeardBody : public hkRigidBody {
public:
    void addContactListener(hkContactListener *listener);                                   // 0x550390
    void addActivationListener(hkEntityActivationListener *listener);                       // 0x550350
};

// A body of a ragdoll and the bone that it moves: 8 bytes.
struct FSkeletonBody {
    BYTE         Bone;
    hkHeardBody *Body;
};

// Tells an actor what its bodies meet: 0x10 bytes. The tables are at 0x110da560, 0x110da554 and 0x110da548.
class UnrealEntityListener : public hkEntityListener, public hkContactListener, public hkEntityActivationListener {
public:
    UnrealEntityListener(hkRigidBody *Body, AActor *InOwner);                               // 0x1b6d00
    UnrealEntityListener(TArray<FSkeletonBody> &Bodies, AActor *InOwner);                   // 0x1b6e10

    virtual void contactAdded(hkContactAddedEvent &event);
    virtual void contactRemoved(hkContactRemovedEvent &event);
    virtual void contactProcessed(hkContactProcessedEvent &event);
    virtual void entityDeactivated(hkEntity *entity);
    virtual void entityActivated(hkEntity *entity);

    AActor *Owner;                          // 0xc
};

// Every listener that was made. The end of the level deletes them (0x1b6c00).
extern TArray<UnrealEntityListener *> GEntityListeners;    // 0x111fa7f8

#endif // CAMPAIGN_PHYSICS_ENTITY_LISTENER_H
