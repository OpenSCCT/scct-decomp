// import_motor.cpp -- reads a motor from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_motor.h"
#include "import_rigid_body.h"
#include "import_subspace.h"
#include "import_world.h"

// Constructor.
hkImportMotor::hkImportMotor(hkImportSubspace* subspace) : hkImportAction(subspace)
{
    makeName();
    m_body = 0;
    m_action = 0;
}

// What the file calls the object.
const char* hkImportMotor::getTypeName() const
{
    return "Motor";
}

// How many there were so far.
int hkImportMotor::getCount() const
{
    return s_count;
}

// The action that was made from the file.
hkAction* hkImportMotor::getAction() const
{
    return m_action;
}

// Destructor.
hkImportMotor::~hkImportMotor()
{
    if (m_action) {
        m_action->removeReference();
        m_action = 0;
    }
}

// Makes the reader when the type is its own.
hkImportAction* hkMotorImporter::create(const hkImportToken& type, hkImportSubspace* subspace,
    hkImportLog& log)
{
    if (type == "Motor") {
        return new hkImportMotor(subspace);
    }
    return 0;
}

// Reads the action.
void hkImportMotor::read(hkImportStream& stream, hkImportLog& log)
{
    const hkImportTransform& transform = m_subspace->getWorld()->getTransform();
    stream >> m_text;
    setName(m_text);
    log.enterSection("MOTOR ACTION", m_text);
    stream.expect("RIGID_BODY");
    stream >> m_text;
    m_body = m_subspace->findRigidBody(m_text);
    hkRigidBody* body;
    if (!m_body || !(body = m_body->getRigidBody())) {
        char message[200];
        hkString::sprintf(message, "Unknown rigid body in motor: %s", m_name);
        log.addMessage(message);
        skipSection(message, stream, "END_ACTION", log, true);
        return;
    }
    hkVector4 axis;
    stream.expect("AXIS");
    stream >> axis;
    transform.transformVector(axis);
    hkReal angularSpeed;
    stream.expect("ANGULAR_SPEED");
    stream >> angularSpeed;
    transform.transformAngle(angularSpeed);
    hkReal gain;
    stream.expect("GAIN");
    stream >> gain;
    axis.setRotated(m_body->getTransform().m_rotation, axis);
    m_action = new hkMotorAction(body, axis, angularSpeed, gain);
    m_action->setName(getName().getText());
    stream.expect("END_ACTION");
    log.leaveSection();
}
