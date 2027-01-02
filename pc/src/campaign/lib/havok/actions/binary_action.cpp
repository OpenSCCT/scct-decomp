// binary_action.cpp -- actions between two bodies
//
// The names of the functions are invented.
#include "../hk_world.h"
#include "../rigid_body.h"
#include "binary_action.h"

// Tells both bodies about the action.
void hkBinaryAction::addToBodies()
{
    if (m_bodyA) {
        m_bodyA->addReference();
        m_bodyA->addAction(this);
    }
    if (m_bodyB) {
        m_bodyB->addReference();
        m_bodyB->addAction(this);
    }
}

// Fills a construction record.
void hkBinaryAction::getCinfo(Cinfo& cinfo) const
{
    hkAction::getCinfo(cinfo);
    cinfo.m_bodyA = m_bodyA;
    cinfo.m_bodyB = m_bodyB;
}

// Changes the first body.
void hkBinaryAction::setBodyA(hkRigidBody* body)
{
    if (m_bodyA) {
        m_bodyA->removeAction(this);
        m_bodyA->removeReference();
        m_bodyA = 0;
    }
    m_bodyA = body;
    m_bodyA->addReference();
    m_bodyA->addAction(this);
}

// Changes the second body.
void hkBinaryAction::setBodyB(hkRigidBody* body)
{
    if (m_bodyB) {
        m_bodyB->removeAction(this);
        m_bodyB->removeReference();
        m_bodyB = 0;
    }
    m_bodyB = body;
    m_bodyB->addReference();
    m_bodyB->addAction(this);
}

// Constructor.
hkBinaryAction::hkBinaryAction(const Cinfo& cinfo) : hkAction(cinfo), m_bodyA(cinfo.m_bodyA),
    m_bodyB(cinfo.m_bodyB)
{
    addToBodies();
}

// Leaves the world when one of the bodies does.
void hkBinaryAction::entityRemoved(hkEntity* entity)
{
    if (m_world) {
        m_world->removeAction(this);
    }
}

// Destructor.
hkBinaryAction::~hkBinaryAction()
{
    if (m_bodyA) {
        m_bodyA->removeAction(this);
        m_bodyA->removeReference();
        m_bodyA = 0;
    }
    if (m_bodyB) {
        m_bodyB->removeAction(this);
        m_bodyB->removeReference();
        m_bodyB = 0;
    }
}

// Constructor.
hkBinaryAction::hkBinaryAction(hkRigidBody* bodyA, hkRigidBody* bodyB) : m_bodyA(bodyA),
    m_bodyB(bodyB)
{
    addToBodies();
}

// Adds both bodies to a list.
void hkBinaryAction::getBodies(hkArray<hkEntity*>& bodies)
{
    bodies.pushBack(m_bodyA);
    bodies.pushBack(m_bodyB);
}
