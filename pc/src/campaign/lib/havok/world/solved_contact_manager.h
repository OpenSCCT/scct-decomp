// solved_contact_manager.h -- hands the contacts of two bodies to the solver, which pushes the bodies apart
//
// The names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_SOLVED_CONTACT_MANAGER_H
#define CAMPAIGN_LIB_HAVOK_WORLD_SOLVED_CONTACT_MANAGER_H

#include "../constraints/contact_constraint.h"
#include "contact_managers.h"

// Keeps the contact points of two bodies in a constraint (table at 0x1114ddbc).
class hkSolvedContactManager : public hkContactManager {
public:
    HK_COUNTED_ALLOCATION(HK_USE_CONTACT_MANAGER)

    hkSolvedContactManager(hkWorld* world, hkEntity* entityA, hkEntity* entityB); // 0x568070
    virtual ~hkSolvedContactManager();                                           // 0x568020

    virtual unsigned short addContactPoint(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkProcessPoint& point);
    virtual void removeContactPoint(unsigned short id);
    virtual void processContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                const hkCollisionInput& input, hkProcessResult& result);
    virtual void cleanup(); // 0x568060
    virtual hkContactPointProperties* getProperties(unsigned short id);
    virtual hkContactPoint* getContactPoint(unsigned short id);
    virtual void getAllIds(hkArray<unsigned short>& ids); // 0x567c10

    hkWorld* m_world;
    // How many steps remain before the listeners are told again.
    int m_stepsToEvent;
    hkContactConstraint m_constraint;
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_SOLVED_CONTACT_MANAGER_H
