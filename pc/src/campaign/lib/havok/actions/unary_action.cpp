// unary_action.cpp -- an action on one body
//
// The names of the functions are invented where the class table of the library does not give them.
#include "unary_action.h"
#include "../hk_world.h"

// Acts on another body from now on.
void hkUnaryAction::setBody(hkEntity* body)
{
    if (m_body) {
        m_body->removeAction(this);
        m_body->removeReference();
        m_body = 0;
    }
    m_body = body;
    body->addAction(this);
    m_body->addReference();
}

// The world that the action is in.
hkWorld* hkUnaryAction::getWorld() const
{
    return m_world;
}

// Constructor from a construction record.
hkUnaryAction::hkUnaryAction(const Cinfo& cinfo) : hkAction(cinfo), m_body(cinfo.m_body)
{
    if (m_body) {
        m_body->addAction(this);
        m_body->addReference();
    }
}

// The action goes with its body.
void hkUnaryAction::entityRemoved(hkEntity* entity)
{
    if (m_world) {
        m_world->removeAction(this);
    }
}

// Lets the body go.
hkUnaryAction::~hkUnaryAction()
{
    if (m_body) {
        m_body->removeAction(this);
        m_body->removeReference();
        m_body = 0;
    }
}

// Constructor for a body.
hkUnaryAction::hkUnaryAction(hkEntity* body) : m_body(body)
{
    if (m_body) {
        m_body->addAction(this);
        m_body->addReference();
    }
}

// Puts the body at the end of a row.
void hkUnaryAction::getBodies(hkArray<hkEntity*>& bodies)
{
    hkEntity* body = m_body;
    bodies.pushBack(body);
}
