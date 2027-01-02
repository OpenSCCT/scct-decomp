// collidable_setup.cpp -- constructors of the things that the collision detection knows, out of line
//
// The names are invented.
#include "../collidable.h"

// VIEW: part of hkCollisionBody, to be joined with collision.h
class hkCollisionBodyStart : public hkCollisionBody {
public:
    hkCollisionBodyStart(const hkShape* shape, const hkMotionState* motion);
};

// VIEW: part of hkBroadPhaseHandle, to be joined with collidable.h
class hkBroadPhaseHandleStart {
public:
    hkBroadPhaseHandleStart(int type);

    int m_id;
    unsigned int m_uid;
    int m_type;
    unsigned int m_collisionFilterInfo;
};

// VIEW: part of hkCollidable, to be joined with collidable.h
class hkCollidableStart : public hkCollisionBodyStart, public hkBroadPhaseHandleStart {
public:
    hkCollidableStart(const hkShape* shape, const hkMotionState* motion, int type);

    void* m_owner;
};

// The part of a body that a shape stands for.
hkCollisionBodyStart::hkCollisionBodyStart(const hkShape* shape, const hkMotionState* motion)
{
    m_shape = shape;
    m_motion = motion;
    m_parent = 0;
    m_shapeKey = -1;
}

// A thing that the broad phase does not know yet.
hkBroadPhaseHandleStart::hkBroadPhaseHandleStart(int type)
{
    m_id = 0;
    m_type = type;
    m_uid = 0;
    m_collisionFilterInfo = 0;
}

// A body or a phantom that is not in the world yet.
hkCollidableStart::hkCollidableStart(const hkShape* shape, const hkMotionState* motion, int type)
    : hkCollisionBodyStart(shape, motion), hkBroadPhaseHandleStart(type)
{
    m_owner = 0;
}
