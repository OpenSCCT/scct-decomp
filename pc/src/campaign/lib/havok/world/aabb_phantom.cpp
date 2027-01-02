// aabb_phantom.cpp -- hkAabbPhantom, a box in the world that knows what is inside and casts rays at
// it
#include "phantom_views.h"

// Whether no coordinate differs by more than the tolerance. The fourth number does not count.
static __forceinline hkBool isNear(const hkVector4& a, const hkVector4& b, hkReal tolerance)
{
    hkVector4 difference;
    difference.setSub(a, b);
    difference.setAbs(difference);
    bool largerX = tolerance < difference.x;
    bool largerY = tolerance < difference.y;
    bool largerZ = tolerance < difference.z;
    bool largerW = tolerance < difference.w;
    return ((largerX * 8 | largerY * 4 | largerZ * 2 | largerW) & 0xe) == 0;
}

// An object with a shape but without a world.
hkWorldObject::hkWorldObject(const hkShape* shape, int type) : m_world(0), m_collidable(shape, type)
{
    m_collidable.m_owner = this;
    if (shape != 0) {
        const_cast<hkShape*>(shape)->addReference();
    }
}

// A phantom with a shape.
hkPhantom::hkPhantom(const hkShape* shape, int type) : hkWorldObject(shape, type)
{
    m_collidable.m_owner = this;
}

// Tells the listeners, the newest first, about something that comes near. Returns whether it has to
// stay outside.
int hkPhantom::fireCollidableAdded(hkCollidable* collidable, hkBool wasInside)
{
    hkPhantomAddedEvent event;
    event.m_phantom = this;
    event.m_collidable = collidable;
    event.m_wasInside = wasInside;
    event.m_isRejected = wasInside ? 1 : 0;
    for (int i = m_overlapListeners.getSize() - 1; i >= 0; i--) {
        hkPhantomOverlapListener* listener = m_overlapListeners[i];
        if (listener != 0) {
            listener->collidableAdded(event);
        }
    }
    return event.m_isRejected;
}

// Tells the listeners, the newest first, about something that goes away.
void hkPhantom::fireCollidableRemoved(hkCollidable* collidable, hkBool wasInside)
{
    hkPhantomRemovedEvent event;
    event.m_collidable = collidable;
    event.m_phantom = this;
    event.m_wasInside = wasInside;
    for (int i = m_overlapListeners.getSize() - 1; i >= 0; i--) {
        hkPhantomOverlapListener* listener = m_overlapListeners[i];
        if (listener != 0) {
            listener->collidableRemoved(event);
        }
    }
}

// Fills the construction record of the phantom.
void hkAabbPhantom::getCinfo(Cinfo& cinfo) const
{
    hkWorldObject::getCinfo(cinfo);
    cinfo.m_aabb = m_aabb;
}

// Takes the values of a construction record.
void hkAabbPhantom::updateFromCinfo(const Cinfo& cinfo)
{
    hkWorldObject::updateFromCinfo(cinfo);
    if (!isNear(m_aabb.m_min, cinfo.m_aabb.m_min, 0.0001f) ||
        !isNear(m_aabb.m_max, cinfo.m_aabb.m_max, 0.0001f)) {
        m_aabb.m_min = cinfo.m_aabb.m_min;
        m_aabb.m_max = cinfo.m_aabb.m_max;
        updateBroadPhase(m_aabb);
    }
}

// Moves the box.
void hkAabbPhantom::setAabb(const hkAabb& aabb)
{
    m_aabb = aabb;
    updateBroadPhase(m_aabb);
}

// Something left the box.
void hkAabbPhantom::collidableRemoved(hkCollidable* collidable)
{
    int i = m_overlappingCollidables.indexOf(collidable);
    fireCollidableRemoved(collidable, i >= 0);
    if (i >= 0) {
        m_overlappingCollidables.removeAt(i);
    }
}

// The box of the phantom is its own.
void hkAabbPhantom::calcAabb(hkAabb& aabb)
{
    aabb = m_aabb;
}

// Something came into the box.
void hkAabbPhantom::collidableAdded(hkCollidable* collidable, hkBool isUpdate)
{
    hkBool isInside = false;
    if (isUpdate) {
        for (int i = 0; i < m_overlappingCollidables.getSize(); i++) {
            if (m_overlappingCollidables[i] == collidable) {
                isInside = true;
                break;
            }
        }
    }
    if (fireCollidableAdded(collidable, isInside) == 0 && !isInside) {
        m_overlappingCollidables.pushBack(collidable);
    }
}

// A phantom from a construction record.
hkAabbPhantom::hkAabbPhantom(const Cinfo& cinfo) : hkPhantom(0, hkCollidable::TYPE_PHANTOM)
{
    m_aabb = cinfo.m_aabb;
    m_collidable.m_collisionFilterInfo = cinfo.m_collisionFilterInfo;
}

// Forgets what is in the box.
hkAabbPhantom::~hkAabbPhantom()
{
}
