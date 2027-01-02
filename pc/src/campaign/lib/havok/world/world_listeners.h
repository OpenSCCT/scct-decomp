// world_listeners.h -- the objects that hear what happens in the world
//
// The names in this file are invented; the class table of the library has none of these classes.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_WORLD_LISTENERS_H
#define CAMPAIGN_LIB_HAVOK_WORLD_WORLD_LISTENERS_H

#include "../actions/action.h"
#include "../collision.h"
#include "../hk_array.h"

class hkConstraint;
class hkContactPointProperties;
class hkPhantom;
class hkSimulationIsland;

// Hears of actions.
class hkActionListener {
public:
    virtual ~hkActionListener() {}
    virtual void unk_04() {}
    virtual void actionAdded(hkAction* action) {}
    virtual void actionRemoved(hkAction* action) {}
};

// Hears of phantoms.
class hkWorldPhantomListener {
public:
    virtual ~hkWorldPhantomListener() {}
    virtual void phantomRemoved(hkPhantom* phantom) {}
    virtual void phantomAdded(hkPhantom* phantom) {}
};

// Hears of constraints.
class hkConstraintListener {
public:
    virtual ~hkConstraintListener() {}
    virtual void unk_04() {}
    virtual void constraintAdded(hkConstraint* constraint) {}
    virtual void constraintRemoved(hkConstraint* constraint) {}
};

// Hears that the world goes away.
class hkWorldDeletionListener {
public:
    virtual ~hkWorldDeletionListener() {}
    virtual void worldDeleted(hkWorld* world) {}
};

// Hears that a group of bodies falls asleep or wakes up.
class hkIslandActivationListener {
public:
    virtual ~hkIslandActivationListener() {}
    virtual void islandActivated(hkSimulationIsland* island) {}
    virtual void islandDeactivated(hkSimulationIsland* island) {}
};

// The same for one body.
class hkEntityActivationListener {
public:
    virtual ~hkEntityActivationListener() {}
    virtual void entityDeactivated(hkEntity* entity) {}
    virtual void entityActivated(hkEntity* entity) {}
};

// Hears that a step of the world has come to a certain point.
class hkStepListener {
public:
    virtual ~hkStepListener() {}
    virtual void stepReached(hkWorld* world, const hkStepInfo& stepInfo) {}
};

// A contact point that begins.
class hkContactAddedEvent {
public:
    hkContactAddedEvent(unsigned short id, hkContactManager* manager, const hkCollisionBody& bodyA,
                        const hkCollisionBody& bodyB, const hkContactPoint* contact,
                        hkContactPointProperties* properties, hkReal speed) // 0x5671a0
        : m_id(id), m_manager(manager), m_bodyA(&bodyA), m_bodyB(&bodyB), m_contact(contact),
          m_properties(properties), m_speed(speed)
    {
    }

    enum { ANSWER_ACCEPT = 0, ANSWER_REJECT = 1 };

    unsigned short m_id;
    hkContactManager* m_manager;
    const hkCollisionBody* m_bodyA;
    const hkCollisionBody* m_bodyB;
    // The body whose listeners are told, or 0 while the world tells its own.
    hkEntity* m_entity;
    const hkContactPoint* m_contact;
    // How the solver treats the point; 0 when the bodies are not pushed apart.
    hkContactPointProperties* m_properties;
    // How fast the bodies meet, along the normal.
    hkReal m_speed;
    int m_answer;
};

// A contact point that ends.
class hkContactRemovedEvent {
public:
    hkContactRemovedEvent(unsigned short id, hkContactManager* manager, hkEntity* entityA, hkEntity* entityB) // 0x5671e0
        : m_id(id), m_manager(manager), m_entityA(entityA), m_entityB(entityB)
    {
    }

    unsigned short m_id;
    hkContactManager* m_manager;
    hkEntity* m_entityA;
    hkEntity* m_entityB;
    // The body whose listeners are told, or 0 while the world tells its own.
    hkEntity* m_entity;
};

// The contact points of two bodies after a step of the collision detection.
class hkContactProcessedEvent {
public:
    hkContactProcessedEvent(hkContactManager* manager, const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                            hkProcessResult& result) // 0x567210
        : m_manager(manager), m_bodyA(&bodyA), m_bodyB(&bodyB), m_result(&result)
    {
    }

    hkContactManager* m_manager;
    const hkCollisionBody* m_bodyA;
    const hkCollisionBody* m_bodyB;
    hkProcessResult* m_result;
    // The body whose listeners are told, or 0 while the world tells its own.
    hkEntity* m_entity;
};

// Hears of contacts.
class hkContactListener {
public:
    virtual void contactAdded(hkContactAddedEvent& event) = 0;
    virtual void contactRemoved(hkContactRemovedEvent& event) = 0;
    virtual void contactProcessed(hkContactProcessedEvent& event) = 0;
};

// Stays in front of the other listeners and notes whether a pair has contacts at all.
class hkFirstContactListener : public hkBaseObject, public hkContactListener {
public:
    HK_COUNTED_ALLOCATION(4)

    virtual void contactAdded(hkContactAddedEvent& event);
    virtual void contactRemoved(hkContactRemovedEvent& event);
    virtual void contactProcessed(hkContactProcessedEvent& event);

    enum { STATE_FOUND = 0, STATE_NONE = 2 };

    int m_state;
    hkReal m_minDistance;
};

// A listener that goes away while others are told leaves an empty place. This closes those places.
template<class T> __forceinline void hkRemoveEmptyPlaces(hkArray<T*>& listeners)
{
    for (int i = listeners.getSize() - 1; i >= 0; --i) {
        if (listeners[i] == 0) {
            listeners.removeAtInOrder(i);
        }
    }
}

// Each of these tells all listeners of one kind, the newest first, and then drops the places of those that went away.
void hkFireActionAdded(hkWorld* world, hkAction* action);                   // 0x5666d0
void hkFireActionRemoved(hkWorld* world, hkAction* action);                 // 0x566740
void hkFireEntityAdded(hkWorld* world, hkEntity* entity);                   // 0x5667b0
void hkFireEntityRemoved(hkWorld* world, hkEntity* entity);                 // 0x566820
void hkFirePhantomAdded(hkWorld* world, hkPhantom* phantom);                // 0x566890
void hkFirePhantomRemoved(hkWorld* world, hkPhantom* phantom);              // 0x566900
void hkFireConstraintAdded(hkWorld* world, hkConstraint* constraint);       // 0x566970
void hkFireConstraintRemoved(hkWorld* world, hkConstraint* constraint);     // 0x5669e0
void hkFireContactAdded(hkWorld* world, hkContactAddedEvent& event);             // 0x566a50
void hkFireContactRemoved(hkWorld* world, hkContactRemovedEvent& event);           // 0x566ae0
void hkFireContactProcessed(hkWorld* world, hkContactProcessedEvent& event);         // 0x566b70
void hkFireWorldDeleted(hkWorld* world);                                    // 0x566c00
void hkFireIslandActivated(hkWorld* world, hkSimulationIsland* island);     // 0x566c70
void hkFireIslandDeactivated(hkWorld* world, hkSimulationIsland* island);   // 0x566d50
void hkFireStepEnded(hkWorld* world, const hkStepInfo& stepInfo);           // 0x566e30
void hkFireCollided(hkWorld* world, const hkStepInfo& stepInfo);            // 0x566ed0

void hkFireIslandIntegrated(hkWorld* world, hkSimulationIsland* island, const hkStepInfo& stepInfo); // 0x566f60
void hkFireIslandCollided(hkWorld* world, hkSimulationIsland* island, const hkStepInfo& stepInfo);   // 0x566ff0

// A body tells its own listeners (0x563600, 0x563690).
void hkFireOwnEntityDeleted(hkEntity* entity);
void hkFireOwnEntityRemoved(hkEntity* entity);
void hkFireOwnEntityAdded(hkEntity* entity);                                         // 0x563720
void hkFireOwnContactAdded(hkEntity* entity, hkContactAddedEvent& event);            // 0x5637b0
void hkFireOwnContactRemoved(hkEntity* entity, hkContactRemovedEvent& event);        // 0x563820
void hkFireOwnContactProcessed(hkEntity* entity, hkContactProcessedEvent& event);    // 0x563890

#endif // CAMPAIGN_LIB_HAVOK_WORLD_WORLD_LISTENERS_H
