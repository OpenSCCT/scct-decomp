// contact_managers.h -- the objects that hand the contacts of two bodies on, to the solver or to the listeners alone
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_CONTACT_MANAGERS_H
#define CAMPAIGN_LIB_HAVOK_WORLD_CONTACT_MANAGERS_H

#include "../collision_dispatcher.h"
#include "broad_phase.h"

class hkEntity;
class hkWorld;

enum { HK_USE_CONTACT_MANAGER = 0x1d };

// Makes managers that push the bodies apart with a constraint (table at 0x1114ddb4).
class hkSolvedContactManagerFactory : public hkContactManagerFactory {
public:
    HK_COUNTED_ALLOCATION(HK_USE_CONTACT_MANAGER)

    hkSolvedContactManagerFactory(hkWorld* world); // 0x567e60

    virtual hkContactManager* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                     const hkCollisionInput& input);

    hkWorld* m_world;
};

// Keeps no contact points and only tells the listeners of them (table at 0x1114dd88).
class hkReportingContactManager : public hkContactManager {
public:
    HK_COUNTED_ALLOCATION(HK_USE_CONTACT_MANAGER)

    hkReportingContactManager(hkWorld* world, hkEntity* entityA, hkEntity* entityB); // 0x567400

    virtual unsigned short addContactPoint(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkProcessPoint& point);
    virtual void removeContactPoint(unsigned short id);
    virtual void processContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                const hkCollisionInput& input, hkProcessResult& result);
    virtual void cleanup();

    hkWorld* m_world;
    hkEntity* m_entityA;
    hkEntity* m_entityB;
    // How many steps remain before the listeners are told again.
    int m_stepsToEvent;
};

// Makes managers that only tell the listeners (table at 0x1114dda8).
class hkReportingContactManagerFactory : public hkContactManagerFactory {
public:
    HK_COUNTED_ALLOCATION(HK_USE_CONTACT_MANAGER)

    hkReportingContactManagerFactory(hkWorld* world); // 0x567590

    virtual hkContactManager* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                     const hkCollisionInput& input);

    hkWorld* m_world;
};

// Does nothing with the contacts.
class hkNullContactManager : public hkContactManager {
public:
    virtual unsigned short addContactPoint(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkProcessPoint& point) // 0x552500
    {
        return 0;
    }
    virtual void removeContactPoint(unsigned short id) {} // 0x552510
    virtual void processContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                const hkCollisionInput& input, hkProcessResult& result) {} // 0x552520
    virtual void cleanup() {} // 0x552530
};

// Has one manager for all pairs, which does nothing.
class hkNullContactManagerFactory : public hkContactManagerFactory {
public:
    HK_COUNTED_ALLOCATION(4)

    virtual hkContactManager* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                     const hkCollisionInput& input) // 0x553a00
    {
        return &m_manager;
    }

    hkNullContactManager m_manager;
};

// Hands the pairs of a phantom and another thing to the phantom.
class hkPhantomBroadPhaseListener : public hkBroadPhaseListener {
public:
    HK_SIZED_ALLOCATION(hkPhantomBroadPhaseListener, HK_USE_LISTENER)

    virtual void pairAdded(hkBroadPhasePair& pair);   // 0x567080
    virtual void pairRemoved(hkBroadPhasePair& pair); // 0x567100
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_CONTACT_MANAGERS_H
