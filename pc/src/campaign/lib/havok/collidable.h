// collidable.h -- what a body or a phantom shows to the collision detection
//
// The names in this file are invented; the class descriptions of the library do not cover this type.
#ifndef CAMPAIGN_LIB_HAVOK_COLLIDABLE_H
#define CAMPAIGN_LIB_HAVOK_COLLIDABLE_H

#include "collision.h"

class hkRigidBody;

class hkCollidable : public hkCollisionBody {
public:
    enum { TYPE_BODY = 1, TYPE_PHANTOM = 2 };

    // The body this belongs to, or nothing for a phantom.
    hkRigidBody* getRigidBody() const { return m_type == TYPE_BODY ? static_cast<hkRigidBody*>(m_owner) : 0; }

    int unk_10[2];
    int m_type;
    unsigned int m_collisionFilterInfo;
    void* m_owner;
};

#endif // CAMPAIGN_LIB_HAVOK_COLLIDABLE_H
