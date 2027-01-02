// import_rigid_body.cpp -- reads a body from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_rigid_body.h"
#include "../mass_properties.h"
#include "../shapes.h"
#include "import_collections.h"
#include "import_primitives.h"
#include "import_subspace.h"
#include "import_world.h"

// Constructor.
hkImportRigidBody::hkImportRigidBody(hkImportRigidBodyCollection* collection)
{
    makeName();
    m_collection = collection;
    s_count++;
    m_body = 0;
    m_isCollisionDisabled = false;
    m_isInactive = false;
    m_transform = hkIdentityTransform;
    m_correction = 0;
}

// What the file calls the object.
const char* hkImportRigidBody::getTypeName() const
{
    return "RigidBody";
}

// How many there were so far.
int hkImportRigidBody::getCount() const
{
    return s_count;
}

// Destructor.
hkImportRigidBody::~hkImportRigidBody()
{
    for (hkImportPrimitive** it = m_primitives.begin(); it < m_primitives.end(); it++) {
        delete *it;
    }
    if (m_body) {
        m_body->removeReference();
        m_body = 0;
    }
    if (m_correction) {
        delete m_correction;
    }
}

// Reads the body: its shapes, mass, place and speed.
void hkImportRigidBody::read(hkImportStream& stream, hkImportLog& log)
{
    hkBool isKeyframed = false;
    int collisionFilterInfo = 0;
    hkBool isShapeOwned = false;
    hkReal mass = 0.0f;
    const hkImportTransform& importTransform = m_collection->getSubspace()->getWorld()->getTransform();

    stream >> m_text;
    setName(m_text);
    log.enterSection("RIGIDBODY", m_name);
    hkReal elasticity;
    stream.expect("ELLASTICITY");
    stream >> elasticity;
    hkReal staticFriction;
    stream.expect("STATIC_FRICTION");
    stream >> staticFriction;
    hkReal dynamicFriction;
    stream.expect("DYNAMIC_FRICTION");
    stream >> dynamicFriction;
    hkQuaternion rotation;
    stream.expect("ROTATION");
    stream >> rotation;
    importTransform.transformRotation(rotation);
    hkVector4 translation;
    stream.expect("TRANSLATION");
    stream >> translation;
    importTransform.transformVector(translation);
    hkVector4 linearVelocity;
    stream.expect("LINEAR_VELOCITY");
    stream >> linearVelocity;
    hkVector4 angularVelocity;
    stream.expect("ANGULAR_VELOCITY");
    stream >> angularVelocity;
    stream.expect("COLLISIONS_DISABLED");
    stream >> m_isCollisionDisabled;
    hkBool isActive;
    stream.expect("ACTIVE");
    stream >> isActive;
    hkVector4 displacement;
    stream.expect("DISPLACEMENT");
    stream >> displacement;
    importTransform.transformVector(displacement);
    if (stream.getVersion() >= 2000) {
        stream.expect("COLLISION_FILTER_INFO");
        stream >> collisionFilterInfo;
        stream.expect("KEYFRAMED");
        stream >> isKeyframed;
    }

    hkQuaternion noRotation;
    noRotation.setIdentity();
    m_transform = hkTransform(noRotation, displacement);
    hkTransform fileTransform = m_transform;

    stream >> m_token;
    if (m_token == "DISPLAY_BODY") {
        stream >> m_text;
        hkBool castsShadows = false;
        if (stream.getVersion() >= 160) {
            stream.expect("CASTS_SHADOWS");
            stream >> castsShadows;
        }
        stream >> m_token;
    }

    hkRigidBodyCinfo info;
    info.m_friction = staticFriction;
    {
        hkVector4 rotated;
        rotated.setRotated(rotation, displacement);
        info.m_position.setSub(translation, rotated);
    }
    info.m_rotation = rotation;
    info.m_restitution = elasticity;
    info.m_collisionFilterInfo = collisionFilterInfo;
    info.m_mass = 0.0f;

    hkArray<hkShape*> shapes;
    hkArray<hkTransform> transforms;
    hkArray<hkMassElement> elements;
    while (m_token == "BEGIN_PRIMITIVE") {
        stream >> m_token;
        hkImportPrimitive* primitive = hkPrimitiveImporterList::getInstance()->create(m_token,
            this, log);
        if (!primitive) {
            char message[200];
            hkString::sprintf(message, "Primitive not imported: %s", m_token.getText());
            log.addMessage(message);
            skipSection("Unknown primitive type in rigid body", stream, "END_PRIMITIVE", log, true);
        } else {
            primitive->read(stream, log);
            m_primitives.pushBack(primitive);
            if (primitive->getShape()) {
                hkShape* shape = primitive->getShape();
                hkTransform transform;
                transform.setMul(m_transform, primitive->m_transform);
                // The ends of a capsule can take the place of the transform.
                if (shape->getClass() == &hkCapsuleShapeClass) {
                    hkCapsuleShape::Data data;
                    hkCapsuleShape* capsule = static_cast<hkCapsuleShape*>(shape);
                    capsule->getData(data);
                    data.m_vertexA.setTransformedPoint(transform, data.m_vertexA);
                    data.m_vertexB.setTransformedPoint(transform, data.m_vertexB);
                    capsule->setData(data);
                    transform.setIdentity();
                }
                shapes.pushBack(shape);
                transforms.pushBack(transform);
                if (primitive->m_mass > 0.0f) {
                    hkMassElement element;
                    hkReal primitiveMass = primitive->m_mass;
                    hkComputeShapeMassProperties(primitive->getShape(), primitiveMass,
                        element.m_properties);
                    element.m_transform = transform;
                    elements.pushBack(element);
                    mass += primitive->m_mass;
                }
            }
            if (stream.getVersion() < 2000) {
                info.m_collisionFilterInfo |= primitive->m_collisionMask;
            }
        }
        stream >> m_token;
    }

    if (stream.getVersion() < 2000) {
        if (info.m_collisionFilterInfo & 0x80000000) {
            log.addMessage(
                "You are using collision group 32 for one or more of your rigid bodies. This has been "
                "reserved for havok 2 import of disable all collisions.");
            log.addMessage("This could cause some unexpected behavior.");
        }
        if (m_isCollisionDisabled) {
            log.addMessage("In hkexport2, "
                           "the disable all collions option is handled using bit 32 of the group "
                       "collision filter.");
            info.m_collisionFilterInfo |= 0x80000000;
        }
    }
    if (shapes.getSize() == 0) {
        char message[200];
        hkString::sprintf(message, "No primitives found, this body will be ignored.");
        if (m_token == "END_RIGID_BODY") {
            log.addMessage(message);
        } else {
            skipSection(message, stream, "END_RIGID_BODY", log, true);
        }
        log.leaveSection();
        return;
    }

    if (isKeyframed) {
        info.m_motionType = hkMotion::TYPE_KEYFRAMED;
    } else {
        info.m_motionType = hkMotion::TYPE_FIXED;
        if (mass != 0.0f) {
            info.m_motionType = hkMotion::TYPE_BOX;
        }
    }

    if (shapes.getSize() > 1) {
        hkArray<hkShape*> children;
        hkArray<hkTransformShape*> transformShapes;
        hkShape** shape = shapes.begin();
        hkTransform* transform = transforms.begin();
        for (; shape != shapes.end(); shape++, transform++) {
            if (!transform->isApproximatelyEqual(hkIdentityTransform, 0.001f)) {
                hkTransformShape* transformShape = new hkTransformShape(*shape);
                transformShape->m_transform = *transform;
                children.pushBack(transformShape);
                transformShapes.pushBack(transformShape);
            } else {
                children.pushBack(*shape);
            }
        }
        hkListShape* list = new hkListShape(children.begin(), children.getSize());
        for (hkTransformShape** it = transformShapes.begin(); it != transformShapes.end(); it++) {
            (*it)->removeReference();
        }
        children.clearAndRelease();
        transformShapes.clearAndRelease();
        info.m_shape = list;
        isShapeOwned = true;
    } else {
        info.m_shape = shapes[0];
        hkTransform transform = transforms[0];
        if (!transform.isApproximatelyEqual(hkIdentityTransform, 0.001f)) {
            if (m_collection->getSubspace()->getWorld()->unk_158) {
                // The body itself moves to the place of its only shape.
                hkTransform bodyTransform;
                bodyTransform.m_rotation.set(info.m_rotation);
                bodyTransform.m_translation = info.m_position;
                hkTransform inverse;
                inverse.setInverse(transform);
                inverse.setMulEq(m_transform);
                if (elements.getSize() > 0) {
                    elements[0].m_transform.setIdentity();
                }
                m_transform = inverse;
                hkTransform placed;
                placed.setMul(bodyTransform, transform);
                info.m_rotation.setFromRotation(placed.m_rotation);
                info.m_position = placed.m_translation;
            } else {
                hkTransformShape* transformShape = new hkTransformShape(shapes[0]);
                transformShape->m_transform = transform;
                info.m_shape = transformShape;
                isShapeOwned = true;
            }
        }
    }

    if (mass != 0.0f) {
        info.m_inertia.setIdentity();
        hkMassProperties properties;
        hkCombineMassProperties(elements, properties);
        info.m_inertia = properties.m_inertia;
        info.m_mass = properties.m_mass;
        info.m_centerOfMass = properties.m_centerOfMass;
    }
    elements.clearAndRelease();
    if (info.m_motionType != hkMotion::TYPE_FIXED
        && (!info.m_inertia.isOk() || info.m_inertia(0, 0) <= 0.0f)) {
        char message[200];
        hkString::sprintf(message, "Invalid inertial tensor for rigid body, "
                                   "this body will be ignored.");
        if (m_token == "END_RIGID_BODY") {
            log.addMessage(message);
        } else {
            skipSection(message, stream, "END_RIGID_BODY", log, true);
        }
        log.leaveSection();
        return;
    }

    m_body = new hkRigidBody(info);
    hkTransform correction;
    correction.setMulMulInverse(fileTransform, m_transform);
    if (!correction.isApproximatelyEqual(hkIdentityTransform, 0.001f)) {
        m_correction = new hkTransform(correction);
    }
    if (isShapeOwned) {
        info.m_shape->removeReference();
    }
    shapes.clearAndRelease();
    if (m_token != "END_RIGID_BODY") {
        hkImportError("Unexpected token importing rigidbody");
    }
    if (m_body->getMass() != 0.0f) {
        m_body->setLinearVelocity(linearVelocity);
        m_body->setAngularVelocity(angularVelocity);
    }
    setInactive(!isActive);
    m_body->setName(getName().getText());
    log.leaveSection();
}
