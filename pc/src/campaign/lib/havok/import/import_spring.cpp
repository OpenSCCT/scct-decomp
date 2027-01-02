// import_spring.cpp -- reads a spring from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_spring.h"
#include "import_rigid_body.h"
#include "import_subspace.h"
#include "import_world.h"

// Constructor.
hkImportSpring::hkImportSpring(hkImportSubspace* subspace) : hkImportAction(subspace)
{
    makeName();
    m_action = 0;
    m_bodyA = 0;
    m_bodyB = 0;
}

// What the file calls the object.
const char* hkImportSpring::getTypeName() const
{
    return "Spring";
}

// How many there were so far.
int hkImportSpring::getCount() const
{
    return s_count;
}

// The action that was made from the file.
hkAction* hkImportSpring::getAction() const
{
    return m_action;
}

// Destructor.
hkImportSpring::~hkImportSpring()
{
    if (m_action) {
        m_action->removeReference();
        m_action = 0;
    }
}

// Makes the reader when the type is its own.
hkImportAction* hkSpringImporter::create(const hkImportToken& type, hkImportSubspace* subspace,
    hkImportLog& log)
{
    if (type == "Spring") {
        return new hkImportSpring(subspace);
    }
    return 0;
}

// Reads the action.
void hkImportSpring::read(hkImportStream& stream, hkImportLog& log)
{
    hkBool hasTwoBodies = true;
    const hkImportTransform& transform = m_subspace->getWorld()->getTransform();
    stream >> m_text;
    setName(m_text);
    log.enterSection("SPRING", m_text);
    stream.expect("COLLECTION");
    stream >> m_text;
    stream.expect("BODY_A");
    stream >> m_text;
    m_bodyA = m_subspace->findRigidBody(m_text);
    hkRigidBody* bodyA = m_bodyA->getRigidBody();
    hkRigidBody* bodyB;
    hkVector4 pointA;
    hkVector4 pointB;
    if (!m_bodyA || !bodyA) {
        char message[200];
        hkString::sprintf(message, "Unknown Rigidbody in Spring: %s", m_name);
        skipSection(message, stream, "END_ACTION", log, true);
        return;
    }
    stream.expect("POINT_A");
    stream >> pointA;
    transform.transformVector(pointA);
    if (stream.getVersion() >= 1350) {
        stream.expect("HAS_TWO_BODIES");
        stream >> hasTwoBodies;
    }
    if (hasTwoBodies) {
        stream.expect("BODY_B");
        stream >> m_text;
        m_bodyB = m_subspace->findRigidBody(m_text);
        bodyB = m_bodyB->getRigidBody();
        if (!m_bodyB || !bodyB) {
            char message[200];
            hkString::sprintf(message, "Unknown Rigidbody in Spring: %s", m_name);
            skipSection(message, stream, "END_ACTION", log, true);
            return;
        }
    } else {
        bodyB = m_subspace->getWorld()->getHavokWorld()->getFixedRigidBody();
    }
    stream.expect("POINT_B");
    stream >> pointB;
    transform.transformVector(pointB);
    hkReal restitution;
    stream.expect("RESTITUTION");
    stream >> restitution;
    hkReal restLength;
    stream.expect("REST_LENGTH");
    stream >> restLength;
    hkReal damping;
    stream.expect("DAMPING");
    stream >> damping;
    hkBool onCompression = true;
    hkBool onExtension = true;
    if (stream.getVersion() >= 140) {
        stream.expect("ON_COMPRESSION");
        stream >> onCompression;
        stream.expect("ON_EXTENSION");
        stream >> onExtension;
    }
    hkSpringAction::Cinfo cinfo;
    pointA.setTransformedPoint(m_bodyA->getTransform(), pointA);
    if (m_bodyB) {
        pointB.setTransformedPoint(m_bodyB->getTransform(), pointB);
    }
    cinfo.setInBodySpace(bodyA, bodyB, pointA, pointB);
    cinfo.m_damping = damping;
    cinfo.m_strength = restitution;
    cinfo.m_restLength = restLength;
    m_action = new hkSpringAction(cinfo);
    m_action->setName(getName().getText());
    stream.expect("END_ACTION");
    log.leaveSection();
}
