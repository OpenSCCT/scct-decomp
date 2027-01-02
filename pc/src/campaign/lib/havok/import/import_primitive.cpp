// import_primitive.cpp -- what the primitives of a body in a Havok 1 .hke file have in common
//
// The names of the functions are invented.
#include "import_collections.h"
#include "import_primitives.h"
#include "import_rigid_body.h"
#include "import_subspace.h"
#include "import_world.h"

// Destructor.
hkImportPrimitive::~hkImportPrimitive()
{
    if (m_shape) {
        m_shape->removeReference();
    }
}

// Reads what stands behind the part of the type.
void hkImportPrimitive::readEnd(hkImportStream& stream, hkImportLog& log)
{
    stream.expect("COLLISIONS_DISABLED");
    stream >> m_isCollisionDisabled;
    m_shape->setName(getName().getText());
}

// The name of the shape.
hkString hkImportPrimitive::getName() const
{
    hkString name = hkImportObject::getName();
    name += "_SHAPE";
    return name;
}

// Constructor.
hkImportPrimitive::hkImportPrimitive(hkImportRigidBody* body)
{
    m_body = body;
    m_collisionMask = 0;
}

// Reads what stands before the part of the type.
void hkImportPrimitive::readStart(hkImportStream& stream, hkImportLog& log)
{
    const hkImportTransform& transform = m_body->getCollection()->getSubspace()->getWorld()->getTransform();
    stream.expect("MASS");
    stream >> m_mass;
    hkQuaternion rotation;
    stream.expect("ROTATION");
    stream >> rotation;
    transform.transformRotation(rotation);
    hkVector4 translation;
    stream.expect("TRANSLATION");
    stream >> translation;
    transform.transformVector(translation);
    if (stream.getVersion() >= 1350) {
        stream.expect("COLLISION_MASK");
        stream >> m_collisionMask;
    }
    m_transform = hkTransform(rotation, translation);
}
