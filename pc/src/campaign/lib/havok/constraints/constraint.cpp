// constraint.cpp -- hkConstraint, the base of all links between two bodies
//
// The class name is in the library's class table (0x1131bc98). The names of the functions are invented.
#include "../rigid_body.h"
#include "../world/simulation_island.h"
#include "constraint.h"

// VIEW: part of hkEntity, to be joined with rigid_body.h
class hkEntityLists : public hkEntity {
public:
    void addConstraint(hkConstraint* constraint); // 0x5502d0
    void removeConstraint(hkConstraint* constraint);
};

// VIEW: part of hkConstraint, to be joined with constraint.h
class hkConstraintListenerPart : public hkConstraint {
public:
    virtual void entityRemoved(hkEntity* entity);
};

// Takes the values that may change.
void hkConstraint::updateFromCinfo(const Cinfo& cinfo)
{
    m_userData = cinfo.m_userData;
}

// Copies what the constraint is made of.
void hkConstraint::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_bodyA = m_bodyA;
    cinfo.m_bodyB = m_bodyB;
    cinfo.m_userData = m_userData;
}

// Leaves the world together with one of its bodies.
void hkConstraintListenerPart::entityRemoved(hkEntity* entity)
{
    if (m_owner) {
        m_owner->removeConstraint(this);
    }
}

// Destructor: lets go of the bodies.
hkConstraint::~hkConstraint()
{
    if (m_bodyA) {
        static_cast<hkEntityLists*>(m_bodyA)->removeConstraint(this);
        m_bodyA->removeReference();
    }
    if (m_bodyB) {
        static_cast<hkEntityLists*>(m_bodyB)->removeConstraint(this);
        m_bodyB->removeReference();
    }
}

// Links another body in place of the first one.
void hkConstraint::setBodyA(hkEntity* body)
{
    if (body) {
        body->addReference();
        static_cast<hkEntityLists*>(body)->addConstraint(this);
    }
    if (m_bodyA) {
        static_cast<hkEntityLists*>(m_bodyA)->removeConstraint(this);
        m_bodyA->removeReference();
    }
    m_bodyA = body;
}

// Links another body in place of the second one.
void hkConstraint::setBodyB(hkEntity* body)
{
    if (body) {
        body->addReference();
        static_cast<hkEntityLists*>(body)->addConstraint(this);
    }
    if (m_bodyB) {
        static_cast<hkEntityLists*>(m_bodyB)->removeConstraint(this);
        m_bodyB->removeReference();
    }
    m_bodyB = body;
}

// Constructor.
hkConstraint::hkConstraint(const Cinfo& cinfo)
{
    m_owner = 0;
    m_bodyA = 0;
    m_bodyB = 0;
    setBodyA(cinfo.m_bodyA);
    setBodyB(cinfo.m_bodyB);
    m_userData = cinfo.m_userData;
}
