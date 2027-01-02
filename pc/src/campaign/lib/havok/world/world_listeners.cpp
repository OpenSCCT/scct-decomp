// world_listeners.cpp -- tells the listeners of the world what happens in it
//
// The names are invented.
#include "world_listeners.h"
#include "../hk_world.h"
#include "../rigid_body.h"
#include "simulation_island.h"

// Tells that an action came to the world.
void hkFireActionAdded(hkWorld* world, hkAction* action)
{
    for (int i = world->m_actionListeners.getSize() - 1; i >= 0; --i) {
        hkActionListener* listener = world->m_actionListeners[i];
        if (listener != 0) {
            listener->actionAdded(action);
        }
    }
    hkRemoveEmptyPlaces(world->m_actionListeners);
}

// Tells that an action left the world.
void hkFireActionRemoved(hkWorld* world, hkAction* action)
{
    for (int i = world->m_actionListeners.getSize() - 1; i >= 0; --i) {
        hkActionListener* listener = world->m_actionListeners[i];
        if (listener != 0) {
            listener->actionRemoved(action);
        }
    }
    hkRemoveEmptyPlaces(world->m_actionListeners);
}

// Tells that a body came to the world.
void hkFireEntityAdded(hkWorld* world, hkEntity* entity)
{
    for (int i = world->m_entityListeners.getSize() - 1; i >= 0; --i) {
        hkEntityListener* listener = world->m_entityListeners[i];
        if (listener != 0) {
            listener->entityAdded(entity);
        }
    }
    hkRemoveEmptyPlaces(world->m_entityListeners);
}

// Tells that a body left the world.
void hkFireEntityRemoved(hkWorld* world, hkEntity* entity)
{
    for (int i = world->m_entityListeners.getSize() - 1; i >= 0; --i) {
        hkEntityListener* listener = world->m_entityListeners[i];
        if (listener != 0) {
            listener->entityRemoved(entity);
        }
    }
    hkRemoveEmptyPlaces(world->m_entityListeners);
}

// Tells that a phantom came to the world.
void hkFirePhantomAdded(hkWorld* world, hkPhantom* phantom)
{
    for (int i = world->m_phantomListeners.getSize() - 1; i >= 0; --i) {
        hkWorldPhantomListener* listener = world->m_phantomListeners[i];
        if (listener != 0) {
            listener->phantomAdded(phantom);
        }
    }
    hkRemoveEmptyPlaces(world->m_phantomListeners);
}

// Tells that a phantom left the world.
void hkFirePhantomRemoved(hkWorld* world, hkPhantom* phantom)
{
    for (int i = world->m_phantomListeners.getSize() - 1; i >= 0; --i) {
        hkWorldPhantomListener* listener = world->m_phantomListeners[i];
        if (listener != 0) {
            listener->phantomRemoved(phantom);
        }
    }
    hkRemoveEmptyPlaces(world->m_phantomListeners);
}

// Tells that a constraint came to the world.
void hkFireConstraintAdded(hkWorld* world, hkConstraint* constraint)
{
    for (int i = world->m_constraintListeners.getSize() - 1; i >= 0; --i) {
        hkConstraintListener* listener = world->m_constraintListeners[i];
        if (listener != 0) {
            listener->constraintAdded(constraint);
        }
    }
    hkRemoveEmptyPlaces(world->m_constraintListeners);
}

// Tells that a constraint left the world.
void hkFireConstraintRemoved(hkWorld* world, hkConstraint* constraint)
{
    for (int i = world->m_constraintListeners.getSize() - 1; i >= 0; --i) {
        hkConstraintListener* listener = world->m_constraintListeners[i];
        if (listener != 0) {
            listener->constraintRemoved(constraint);
        }
    }
    hkRemoveEmptyPlaces(world->m_constraintListeners);
}

// Tells that a contact begins.
void hkFireContactAdded(hkWorld* world, hkContactAddedEvent& event)
{
    event.m_entity = 0;
    for (int i = world->m_contactListeners.getSize() - 1; i >= 0; --i) {
        hkContactListener* listener = world->m_contactListeners[i];
        if (listener != 0) {
            listener->contactAdded(event);
        }
    }
    hkRemoveEmptyPlaces(world->m_contactListeners);
}

// Tells that a contact ends.
void hkFireContactRemoved(hkWorld* world, hkContactRemovedEvent& event)
{
    event.m_entity = 0;
    for (int i = world->m_contactListeners.getSize() - 1; i >= 0; --i) {
        hkContactListener* listener = world->m_contactListeners[i];
        if (listener != 0) {
            listener->contactRemoved(event);
        }
    }
    hkRemoveEmptyPlaces(world->m_contactListeners);
}

// Tells that a contact was worked on.
void hkFireContactProcessed(hkWorld* world, hkContactProcessedEvent& event)
{
    event.m_entity = 0;
    for (int i = world->m_contactListeners.getSize() - 1; i >= 0; --i) {
        hkContactListener* listener = world->m_contactListeners[i];
        if (listener != 0) {
            listener->contactProcessed(event);
        }
    }
    hkRemoveEmptyPlaces(world->m_contactListeners);
}

// Tells that the world goes away.
void hkFireWorldDeleted(hkWorld* world)
{
    for (int i = world->m_deletionListeners.getSize() - 1; i >= 0; --i) {
        hkWorldDeletionListener* listener = world->m_deletionListeners[i];
        if (listener != 0) {
            listener->worldDeleted(world);
        }
    }
    hkRemoveEmptyPlaces(world->m_deletionListeners);
}

// Tells that an island wakes up, and then the same for each of its bodies.
void hkFireIslandActivated(hkWorld* world, hkSimulationIsland* island)
{
    for (int i = world->m_islandActivationListeners.getSize() - 1; i >= 0; --i) {
        hkIslandActivationListener* listener = world->m_islandActivationListeners[i];
        if (listener != 0) {
            listener->islandActivated(island);
        }
    }
    hkRemoveEmptyPlaces(world->m_islandActivationListeners);
    for (int j = 0; j < island->m_entities.getSize(); ++j) {
        hkArray<hkEntityActivationListener*>& listeners = island->m_entities[j]->m_activationListeners;
        for (int k = listeners.getSize() - 1; k >= 0; --k) {
            if (listeners[k] != 0) {
                listeners[k]->entityActivated(island->m_entities[j]);
            }
        }
        hkRemoveEmptyPlaces(listeners);
    }
}

// Tells that an island falls asleep, and then the same for each of its bodies.
void hkFireIslandDeactivated(hkWorld* world, hkSimulationIsland* island)
{
    for (int i = world->m_islandActivationListeners.getSize() - 1; i >= 0; --i) {
        hkIslandActivationListener* listener = world->m_islandActivationListeners[i];
        if (listener != 0) {
            listener->islandDeactivated(island);
        }
    }
    hkRemoveEmptyPlaces(world->m_islandActivationListeners);
    for (int j = 0; j < island->m_entities.getSize(); ++j) {
        hkArray<hkEntityActivationListener*>& listeners = island->m_entities[j]->m_activationListeners;
        for (int k = listeners.getSize() - 1; k >= 0; --k) {
            if (listeners[k] != 0) {
                listeners[k]->entityDeactivated(island->m_entities[j]);
            }
        }
        hkRemoveEmptyPlaces(listeners);
    }
}

// Tells that a step is done. The last listener of the world hears of it after all others.
void hkFireStepEnded(hkWorld* world, const hkStepInfo& stepInfo)
{
    for (int i = world->m_stepEndListeners.getSize() - 1; i >= 0; --i) {
        hkStepListener* listener = world->m_stepEndListeners[i];
        if (listener != 0) {
            listener->stepReached(world, stepInfo);
        }
    }
    hkRemoveEmptyPlaces(world->m_stepEndListeners);
    hkStepListener* last = world->getLastStepListener();
    if (last != 0) {
        last->stepReached(world, stepInfo);
    }
}

// Tells that all contacts of a step are found.
void hkFireCollided(hkWorld* world, const hkStepInfo& stepInfo)
{
    for (int i = world->m_collisionEndListeners.getSize() - 1; i >= 0; --i) {
        hkStepListener* listener = world->m_collisionEndListeners[i];
        if (listener != 0) {
            listener->stepReached(world, stepInfo);
        }
    }
    hkRemoveEmptyPlaces(world->m_collisionEndListeners);
}
