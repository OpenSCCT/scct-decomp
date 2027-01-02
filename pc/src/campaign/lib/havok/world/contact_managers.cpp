// contact_managers.cpp -- what happens with the contacts of bodies that are not pushed apart, and with phantoms
//
// The names are invented.
#include "contact_managers.h"
#include "../rigid_body.h"
#include "phantom.h"
#include "world_listeners.h"

void hkPhantomBroadPhaseListener::pairAdded(hkBroadPhasePair& pair)
{
    if (pair.m_a->m_type == hkCollidable::TYPE_PHANTOM) {
        hkCollidable* a = static_cast<hkCollidable*>(pair.m_a);
        hkCollidable* b = static_cast<hkCollidable*>(pair.m_b);
        hkPhantom* phantom = static_cast<hkPhantom*>(a->m_owner);
        phantom->collidableAdded(b, false);
    }
    if (pair.m_b->m_type == hkCollidable::TYPE_PHANTOM) {
        hkCollidable* a = static_cast<hkCollidable*>(pair.m_a);
        hkCollidable* b = static_cast<hkCollidable*>(pair.m_b);
        hkPhantom* phantom = static_cast<hkPhantom*>(b->m_owner);
        phantom->collidableAdded(a, false);
    }
}

void hkPhantomBroadPhaseListener::pairRemoved(hkBroadPhasePair& pair)
{
    if (pair.m_a->m_type == hkCollidable::TYPE_PHANTOM) {
        hkCollidable* a = static_cast<hkCollidable*>(pair.m_a);
        hkCollidable* b = static_cast<hkCollidable*>(pair.m_b);
        static_cast<hkPhantom*>(a->m_owner)->collidableRemoved(b);
    }
    if (pair.m_b->m_type == hkCollidable::TYPE_PHANTOM) {
        hkCollidable* a = static_cast<hkCollidable*>(pair.m_a);
        hkCollidable* b = static_cast<hkCollidable*>(pair.m_b);
        static_cast<hkPhantom*>(b->m_owner)->collidableRemoved(a);
    }
}

// The smaller of two numbers.
static inline unsigned short hkMinShort(unsigned short a, unsigned short b) // 0x567230
{
    return a < b ? a : b;
}

// The number of steps between two reports, for a pair the smaller number of the two bodies.
static inline int getStepsToEvent(const hkEntity* entityA, const hkEntity* entityB)
{
    return hkMinShort(entityA->unk_5c, entityB->unk_5c) + 1;
}

static inline hkEntity* getEntity(const hkCollisionBody& body)
{
    return static_cast<const hkCollidable&>(body).getEntity();
}

hkReportingContactManager::hkReportingContactManager(hkWorld* world, hkEntity* entityA, hkEntity* entityB)
{
    m_stepsToEvent = getStepsToEvent(entityA, entityB);
    m_world = world;
    m_entityA = entityA;
    m_entityB = entityB;
}

void hkReportingContactManager::removeContactPoint(unsigned short id)
{
    hkEntity* entityA = m_entityA;
    hkEntity* entityB = m_entityB;
    hkContactRemovedEvent event(id, this, entityA, entityB);
    hkFireContactRemoved(m_world, event);
    if (entityA->m_contactListeners.getSize() != 0) {
        hkFireOwnContactRemoved(entityA, event);
    }
    if (entityB->m_contactListeners.getSize() != 0) {
        hkFireOwnContactRemoved(entityB, event);
    }
}

void hkReportingContactManager::processContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                               const hkCollisionInput& input, hkProcessResult& result)
{
    if (--m_stepsToEvent == 0) {
        hkEntity* entityA = getEntity(bodyA);
        hkEntity* entityB = getEntity(bodyB);
        m_stepsToEvent = getStepsToEvent(entityA, entityB);
        hkContactProcessedEvent event(this, bodyA, bodyB, result);
        hkFireContactProcessed(m_world, event);
        if (entityA->m_contactListeners.getSize() != 0) {
            hkFireOwnContactProcessed(entityA, event);
        }
        if (entityB->m_contactListeners.getSize() != 0) {
            hkFireOwnContactProcessed(entityB, event);
        }
    }
}

void hkReportingContactManager::cleanup()
{
    delete this;
}

unsigned short hkReportingContactManager::addContactPoint(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                          const hkCollisionInput& input, hkProcessPoint& point)
{
    hkEntity* entityA = m_entityA;
    hkEntity* entityB = m_entityB;
    hkVector4 velocityA;
    hkVector4 velocityB;
    entityA->getPointVelocity(point.m_contact.m_position, velocityA);
    entityB->getPointVelocity(point.m_contact.m_position, velocityB);
    hkVector4 velocity;
    velocity.setSub(velocityB, velocityA);
    hkReal speed = velocity.dot3(point.m_contact.m_normal);
    hkContactPoint contact = point.m_contact;
    hkContactAddedEvent event(0, this, bodyA, bodyB, &contact, 0, speed);
    hkFireContactAdded(m_world, event);
    if (entityA->m_contactListeners.getSize() != 0) {
        hkFireOwnContactAdded(entityA, event);
    }
    if (entityB->m_contactListeners.getSize() != 0) {
        hkFireOwnContactAdded(entityB, event);
    }
    return 0;
}

hkReportingContactManagerFactory::hkReportingContactManagerFactory(hkWorld* world)
{
    m_world = world;
}

hkContactManager* hkReportingContactManagerFactory::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                           const hkCollisionInput& input)
{
    hkEntity* entityA = getEntity(bodyA);
    hkEntity* entityB = getEntity(bodyB);
    return new hkReportingContactManager(m_world, entityA, entityB);
}

hkSolvedContactManagerFactory::hkSolvedContactManagerFactory(hkWorld* world)
{
    m_world = world;
}
