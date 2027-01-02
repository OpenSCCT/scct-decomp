// entity_listeners.cpp -- a body tells its own listeners what happens to it
//
// The names are invented.
#include "world_listeners.h"
#include "../constraints/constraint.h"
#include "../rigid_body.h"

// Tells that the body came to the world.
void hkFireOwnEntityAdded(hkEntity* entity)
{
    int i;
    for (i = entity->m_entityListeners.getSize() - 1; i >= 0; --i) {
        if (entity->m_entityListeners[i] != 0) {
            entity->m_entityListeners[i]->entityAdded(entity);
        }
    }
    for (i = 0; i < entity->m_constraints.getSize(); i++) {
        if (entity->m_constraints[i] != 0) {
            entity->m_constraints[i]->entityAdded(entity);
        }
    }
    for (i = 0; i < entity->m_actions.getSize(); i++) {
        if (entity->m_actions[i] != 0) {
            entity->m_actions[i]->entityAdded(entity);
        }
    }
}

// Tells that a contact begins.
void hkFireOwnContactAdded(hkEntity* entity, hkContactAddedEvent& event)
{
    event.m_entity = entity;
    for (int i = entity->m_contactListeners.getSize() - 1; i >= 0; --i) {
        hkContactListener* listener = entity->m_contactListeners[i];
        if (listener != 0) {
            listener->contactAdded(event);
        }
    }
    hkRemoveEmptyPlaces(entity->m_contactListeners);
}

// Tells that a contact ends.
void hkFireOwnContactRemoved(hkEntity* entity, hkContactRemovedEvent& event)
{
    event.m_entity = entity;
    for (int i = entity->m_contactListeners.getSize() - 1; i >= 0; --i) {
        hkContactListener* listener = entity->m_contactListeners[i];
        if (listener != 0) {
            listener->contactRemoved(event);
        }
    }
    hkRemoveEmptyPlaces(entity->m_contactListeners);
}

// Tells that a contact was worked on.
void hkFireOwnContactProcessed(hkEntity* entity, hkContactProcessedEvent& event)
{
    event.m_entity = entity;
    for (int i = entity->m_contactListeners.getSize() - 1; i >= 0; --i) {
        hkContactListener* listener = entity->m_contactListeners[i];
        if (listener != 0) {
            listener->contactProcessed(event);
        }
    }
    hkRemoveEmptyPlaces(entity->m_contactListeners);
}
