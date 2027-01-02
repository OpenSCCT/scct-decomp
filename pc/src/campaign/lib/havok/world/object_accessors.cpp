// object_accessors.cpp -- short members of hkWorld and of the things that are put into it
//
// The names in this file are invented; those of the class descriptions are marked in cinfo_functions.h.
#include "../actions/action.h"
#include "../cinfo_functions.h"
#include "../collision_filters.h"
#include "../constraints/constraint.h"
#include "../hk_world.h"
#include "../rigid_body.h"
#include "phantom.h"

// VIEW: part of hkWorldObject, to be joined with world_object.h. Retail's own copy of the function keeps its answer.
class hkWorldObjectAccess : public hkWorldObject {
public:
    hkBool setFirstShape(hkShape* shape);
};

// The class whose construction record is known as Cinfo to the functions of the class description.
class hkRigidBodyClass {
public:
    typedef hkRigidBodyCinfo Cinfo;
};

// Frees the properties of a construction record of hkRigidBody.
void (*hkDestroyRigidBodyCinfo)(void*) = &hkCinfoFunctionsOf<hkRigidBodyClass>::destroyCinfoFunc;
// 0x559b30, which the header has inline.
hkFakeRigidBodyDeactivator* (*hkGetFakeDeactivator)() = &hkFakeRigidBodyDeactivator::getInstance;

// Adds anything that a file can hold.
void hkWorld::addObject(hkSerializable* object)
{
    if (hkRigidBody::s_class.isInstance(object)) {
        addEntity(static_cast<hkRigidBody*>(object));
    } else if (hkPhantom::s_class.isInstance(object)) {
        addPhantom(static_cast<hkPhantom*>(object));
    } else if (hkConstraint::s_class.isInstance(object)) {
        addConstraint(static_cast<hkConstraint*>(object));
    } else if (hkAction::s_class.isInstance(object)) {
        addAction(static_cast<hkAction*>(object));
    } else if (hkCollisionFilter::s_class.isInstance(object)) {
        setCollisionFilter(static_cast<hkCollisionFilter*>(object), true);
    }
}

// Gives an object its shape. Works only once and only outside of the world.
hkBool hkWorldObjectAccess::setFirstShape(hkShape* shape)
{
    hkBool isFree = m_world == 0;
    bool isTaken = shape && m_collidable.m_shape == 0 && isFree;
    if (isTaken) {
        m_collidable.m_shape = shape;
        shape->addReference();
    }
    return isTaken;
}

// Makes a world from its construction record, for the class description of hkWorld.
void* hkCreateWorld(const void* cinfo)
{
    return new hkWorld(*static_cast<const hkWorldCinfo*>(cinfo));
}
