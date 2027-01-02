// import_dashpot.cpp -- reads a dashpot from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_dashpot.h"
#include "import_rigid_body.h"
#include "import_subspace.h"
#include "import_world.h"

// Constructor.
hkImportDashpot::hkImportDashpot(hkImportSubspace* subspace) : hkImportAction(subspace)
{
    makeName();
    m_action = 0;
    m_bodyA = 0;
    m_bodyB = 0;
}

// What the file calls the object.
const char* hkImportDashpot::getTypeName() const
{
    return "Dashpot";
}

// How many there were so far.
int hkImportDashpot::getCount() const
{
    return s_count;
}

// The action that was made from the file.
hkAction* hkImportDashpot::getAction() const
{
    return m_action;
}

// Destructor.
hkImportDashpot::~hkImportDashpot()
{
    if (m_action) {
        m_action->removeReference();
        m_action = 0;
    }
}

// Makes the reader when the type is its own.
hkImportAction* hkDashpotImporter::create(const hkImportToken& type, hkImportSubspace* subspace,
    hkImportLog& log)
{
    if (type == "Dashpot") {
        return new hkImportDashpot(subspace);
    }
    return 0;
}

// Reads the action.
void hkImportDashpot::read(hkImportStream& stream, hkImportLog& log)
{
    const hkImportTransform& transform = m_subspace->getWorld()->getTransform();
    stream >> m_text;
    setName(m_text);
    log.enterSection("LINEAR DASHPOT", m_text);
    stream.expect("COLLECTION");
    stream >> m_text;
    hkReal strength;
    stream.expect("STRENGTH");
    stream >> strength;
    hkReal damping;
    stream.expect("DAMPING");
    stream >> damping;
    hkBool hasTwoBodies;
    stream.expect("TWO_BODIES");
    stream >> hasTwoBodies;
    stream.expect("BODY_A");
    stream >> m_text;
    m_bodyA = m_subspace->findRigidBody(m_text);
    hkRigidBody* bodyA;
    hkRigidBody* bodyB;
    if (!m_bodyA || !(bodyA = m_bodyA->getRigidBody())) {
        char message[200];
        hkString::sprintf(message, "Unknown Rigidbody in Dashpot: %s", m_name);
        log.addMessage(message);
        skipSection(message, stream, "END_ACTION", log, true);
        return;
    }
    hkVector4 pointA;
    hkVector4 pointB;
    stream.expect("LOCAL_POINT_A");
    stream >> pointA;
    transform.transformVector(pointA);
    if (hasTwoBodies) {
        stream.expect("BODY_B");
        stream >> m_text;
        m_bodyB = m_subspace->findRigidBody(m_text);
        if (!m_bodyB || !(bodyB = m_bodyB->getRigidBody())) {
            char message[200];
            hkString::sprintf(message, "Unknown Rigidbody in Dashpot: %s", m_name);
            log.addMessage(message);
            skipSection(message, stream, "END_ACTION", log, true);
            return;
        }
        stream.expect("LOCAL_POINT_B");
        stream >> pointB;
        transform.transformVector(pointB);
    } else {
        stream.expect("WORLD_POINT_A");
        stream >> pointB;
        transform.transformVector(pointB);
        bodyB = m_subspace->getWorld()->getHavokWorld()->getFixedRigidBody();
    }
    if (m_bodyB) {
        pointB.setTransformedPoint(m_bodyB->getTransform(), pointB);
    }
    pointA.setTransformedPoint(m_bodyA->getTransform(), pointA);
    hkDashpotAction::Cinfo cinfo;
    cinfo.setInBodySpace(bodyA, bodyB, pointA, pointB);
    cinfo.m_strength = strength;
    cinfo.m_damping = damping;
    m_action = new hkDashpotAction(cinfo);
    m_action->setName(getName().getText());
    stream.expect("END_ACTION");
    log.leaveSection();
}
