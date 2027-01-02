// world_viewer.cpp -- the base of what shows what happens in the world
//
// The names of the functions are invented.
#include "hk_world.h"
#include "world_viewer.h"

// Moves the viewer to another world, or to none.
void hkWorldViewer::setWorld(hkWorld* world)
{
    if (m_world) {
        m_world->removeWorldDeletionListener(this);
    }
    m_world = world;
    if (m_world) {
        m_world->addWorldDeletionListener(this);
    }
}

// Takes what draws for the viewer.
void hkWorldViewer::setHandler(hkDisplayHandler* handler)
{
    if (handler) {
        handler->addReference();
    }
    if (m_handler) {
        m_handler->removeReference();
    }
    m_handler = handler;
}

// Leaves a world that goes away.
void hkWorldViewer::worldDeleted(hkWorld* world)
{
    setWorld(0);
}

// Constructor.
hkWorldViewer::hkWorldViewer() : m_world(0), m_handler(0)
{
}

// Destructor.
hkWorldViewer::~hkWorldViewer()
{
    if (m_handler) {
        m_handler->removeReference();
        m_handler = 0;
    }
}
