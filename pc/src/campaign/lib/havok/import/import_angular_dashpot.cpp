// import_angular_dashpot.cpp -- reads an angular dashpot from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_angular_dashpot.h"
#include "import_rigid_body.h"
#include "import_subspace.h"
#include "import_world.h"

// Constructor.
hkImportAngularDashpot::hkImportAngularDashpot(hkImportSubspace* subspace) : hkImportAction(subspace)
{
    makeName();
    m_action = 0;
    m_bodyA = 0;
    m_bodyB = 0;
}

// What the file calls the object.
const char* hkImportAngularDashpot::getTypeName() const
{
    return "AngularDashpot";
}

// How many there were so far.
int hkImportAngularDashpot::getCount() const
{
    return s_count;
}

// The action that was made from the file.
hkAction* hkImportAngularDashpot::getAction() const
{
    return m_action;
}

// Destructor.
hkImportAngularDashpot::~hkImportAngularDashpot()
{
    if (m_action) {
        m_action->removeReference();
        m_action = 0;
    }
}

// Makes the reader when the type is its own.
hkImportAction* hkAngularDashpotImporter::create(const hkImportToken& type, hkImportSubspace* subspace, hkImportLog& log)
{
    if (type == "AngularDashpot") {
        return new hkImportAngularDashpot(subspace);
    }
    return 0;
}

// Reads the action.
void hkImportAngularDashpot::read(hkImportStream& stream, hkImportLog& log)
{
    const hkImportTransform& transform = m_subspace->getWorld()->getTransform();
    stream >> m_text;
    setName(m_text);
    log.enterSection("ANGULAR DASHPOT", m_text);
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
        hkString::sprintf(message, "Unknown Rigidbody in AngularDashpot: %s", m_name);
        skipSection(message, stream, "END_ACTION", log, true);
        return;
    }
    if (hasTwoBodies) {
        stream.expect("BODY_B");
        stream >> m_text;
        m_bodyB = m_subspace->findRigidBody(m_text);
        if (!m_bodyB || !(bodyB = m_bodyB->getRigidBody())) {
            char message[200];
            hkString::sprintf(message, "Unknown Rigidbody in AngularDashpot: %s", m_name);
            skipSection(message, stream, "END_ACTION", log, true);
            return;
        }
    } else {
        bodyB = m_subspace->getWorld()->getHavokWorld()->getFixedRigidBody();
    }
    hkQuaternion rotation;
    stream.expect("ROTATION");
    stream >> rotation;
    transform.transformRotation(rotation);
    hkRotation target;
    target.set(rotation);
    hkRotation localTarget;
    if (m_bodyB) {
        hkRotation inB;
        inB.setMul(m_bodyB->getTransform().m_rotation, target);
        localTarget.setMulInverse(inB, m_bodyA->getTransform().m_rotation);
    } else {
        localTarget.setMulInverse(target, m_bodyA->getTransform().m_rotation);
    }
    hkAngularDashpotAction::Cinfo cinfo;
    cinfo.m_bodyA = bodyA;
    cinfo.m_bodyB = bodyB;
    hkQuaternion localRotation;
    localRotation.setFromRotation(localTarget);
    cinfo.m_rotation = localRotation;
    cinfo.m_damping = damping;
    cinfo.m_strength = strength;
    m_action = new hkAngularDashpotAction(cinfo);
    m_action->setName(getName().getText());
    stream.expect("END_ACTION");
    log.leaveSection();
}
