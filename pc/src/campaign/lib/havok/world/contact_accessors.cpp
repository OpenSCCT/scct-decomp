// contact_accessors.cpp -- small functions of the contact classes and of the island, out of line
//
// The names are invented.
#include "../collision_dispatcher.h"
#include "../constraints/contact_constraint.h"
#include "simulation_island.h"

// VIEW: part of hkContactConstraint, to be joined with contact_constraint.h
class hkContactConstraintAccess : public hkContactConstraint {
public:
    hkContactPoint& findPoint(unsigned short id);
    hkContactPointProperties& findProperties(unsigned short id);
};

// VIEW: part of hkCollisionDispatcher, to be joined with collision_dispatcher.h
class hkCollisionDispatcherAccess : public hkCollisionDispatcher {
public:
    hkContactManagerFactory* findFactory(int qualityA, int qualityB) const;
};

// VIEW: part of hkConstraintOwner, to be joined with simulation_island.h
class hkConstraintOwnerStart : public hkConstraintOwner {
public:
    void clearSizes();
};

// A contact point by its number.
hkContactPoint& hkContactConstraintAccess::findPoint(unsigned short id)
{
    return getPoint(id);
}

// What is known of a contact point, by its number.
hkContactPointProperties& hkContactConstraintAccess::findProperties(unsigned short id)
{
    return getProperties(id);
}

// What makes the contact managers for two qualities of bodies.
hkContactManagerFactory* hkCollisionDispatcherAccess::findFactory(int qualityA, int qualityB) const
{
    return m_contactManagerFactories[qualityA][qualityB];
}

// No constraints and no bodies.
void hkConstraintOwnerStart::clearSizes()
{
    m_maxSizeOfJacobians = 0;
    m_sizeOfJacobians = 0;
    m_sizeOfSchemas = 0;
    m_sizeOfSolverBodies = 0;
    m_numSolverResults = 0;
}
