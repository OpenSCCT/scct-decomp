// entity_listener.cpp -- UnrealEntityListener, which tells an actor what its bodies in the physics world meet
//
// The program allocates such an object under this name. The names of the methods are invented.
#include "entity_listener.h"

// UnrealEntityListener::contactAdded: passes the contact on to the actor
void UnrealEntityListener::contactAdded(hkContactAddedEvent &event)
{
    Owner->HavokListenerContactAdded((hkContactPointAddedEvent &)event);
}

// UnrealEntityListener::contactRemoved: passes the end of a contact on to the actor
void UnrealEntityListener::contactRemoved(hkContactRemovedEvent &event)
{
    Owner->VirtualSlot40((INT)&event);
}

// UnrealEntityListener::contactProcessed: passes a solved contact on to the actor
void UnrealEntityListener::contactProcessed(hkContactProcessedEvent &event)
{
    Owner->VirtualSlot41((INT)&event);
}

// UnrealEntityListener::entityDeactivated: tells the actor that its body came to rest
void UnrealEntityListener::entityDeactivated(hkEntity *entity)
{
    Owner->HavokListenerDeactivation();
}

// UnrealEntityListener::entityActivated: tells the actor that its body moves again
void UnrealEntityListener::entityActivated(hkEntity *entity)
{
    Owner->HavokListenerActivation();
}

// UnrealEntityListener::UnrealEntityListener: listens to one body
UnrealEntityListener::UnrealEntityListener(hkRigidBody *InBody, AActor *InOwner)
    : Owner(InOwner)
{
    hkHeardBody *Body = (hkHeardBody *)InBody;
    Body->addEntityListener(this);
    Body->addContactListener(this);
    Body->addActivationListener(this);
    GEntityListeners.AddItem(this);
}

// UnrealEntityListener::UnrealEntityListener: listens to all bodies of a ragdoll
UnrealEntityListener::UnrealEntityListener(TArray<FSkeletonBody> &Bodies, AActor *InOwner)
    : Owner(InOwner)
{
    for (INT i = 0; i < Bodies.Num(); i++) {
        hkHeardBody *Body = Bodies(i).Body;
        Body->addEntityListener(this);
        Body->addContactListener(this);
        Body->addActivationListener(this);
    }
    GEntityListeners.AddItem(this);
}
