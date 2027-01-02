// collidable.h -- what a body or a phantom shows to the collision detection
//
// The names in this file are invented; the class descriptions of the library do not cover this type.
#ifndef CAMPAIGN_LIB_HAVOK_COLLIDABLE_H
#define CAMPAIGN_LIB_HAVOK_COLLIDABLE_H

#include "collision.h"

class hkEntity;
class hkRigidBody;

class hkCollidable;

// What the broad phase knows of a thing in the world.
class hkBroadPhaseHandle {
public:
    // The thing itself, which this lies in. Retail has it without the test for 0 that a cast between classes brings.
    hkCollidable& getCollidable() const;

    int m_id;
    // Counts up in the order in which the things came to the world. Bodies that never move count down from the end.
    unsigned int m_uid;
    int m_type;
    unsigned int m_collisionFilterInfo;
};

class hkCollidable : public hkCollisionBody, public hkBroadPhaseHandle {
public:
    enum { TYPE_BODY = 1, TYPE_PHANTOM = 2 };

    hkCollidable(const hkShape* shape, int type)
    {
        m_shape = shape;
        m_motion = 0;
        m_parent = 0;
        m_shapeKey = -1;
        m_id = 0;
        m_type = type;
        m_uid = 0;
        m_collisionFilterInfo = 0;
        m_owner = 0;
    }

    // The body this belongs to, or nothing for a phantom.
    hkRigidBody* getRigidBody() const { return m_type == TYPE_BODY ? static_cast<hkRigidBody*>(m_owner) : 0; }

    // The body of something that is known to have one.
    hkEntity* getEntity() const { return static_cast<hkEntity*>(m_owner); }

    void* m_owner;
};

inline hkCollidable& hkBroadPhaseHandle::getCollidable() const
{
    return *reinterpret_cast<hkCollidable*>(reinterpret_cast<int>(this) - sizeof(hkCollisionBody));
}

#endif // CAMPAIGN_LIB_HAVOK_COLLIDABLE_H
