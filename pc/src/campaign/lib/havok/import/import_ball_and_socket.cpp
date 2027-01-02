// import_ball_and_socket.cpp -- reads a ball and socket joint from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "../rigid_body.h"
#include "import_ball_and_socket.h"
#include "import_rigid_body.h"
#include "import_subspace.h"
#include "import_world.h"

// Constructor.
hkImportBallAndSocket::hkImportBallAndSocket(hkImportConstraintSolver* solver) : hkImportConstraint(solver)
{
    makeName();
    m_constraint = 0;
    m_bodyA = 0;
    m_bodyB = 0;
}

// What the file calls the object.
const char* hkImportBallAndSocket::getTypeName() const
{
    return "PointToPoint";
}

// How many there were so far. Nothing counts them.
int hkImportBallAndSocket::getCount() const
{
    return s_count;
}

// The constraint that was made from the file.
hkConstraint* hkImportBallAndSocket::getConstraint() const
{
    return m_constraint;
}

// Destructor.
hkImportBallAndSocket::~hkImportBallAndSocket()
{
    if (m_constraint) {
        m_constraint->removeReference();
        m_constraint = 0;
    }
}

// Makes the reader when the type is its own.
hkImportConstraint* hkBallAndSocketImporter::create(
    const hkImportToken& type, hkImportConstraintSolver* solver, hkImportLog& log)
{
    if (type == "PointToPoint") {
        return new hkImportBallAndSocket(solver);
    }
    if (type == "FatPointToPoint") {
        return new hkImportBallAndSocket(solver);
    }
    return 0;
}

// Reads the constraint.
void hkImportBallAndSocket::read(hkImportStream& stream, hkImportLog& log)
{
    hkReal strength = 0.0f;
    hkReal tau = 0.0f;
    hkReal oldTau = 0.0f;
    hkBool isBreakable = false;
    hkReal linearStrength = 0.0f;
    hkReal angularStrength = 0.0f;
    const hkImportTransform& transform = m_solver->getSubspace()->getWorld()->getTransform();
    stream >> m_text;
    setName(m_text);
    log.enterSection("POINT TO POINT CONSTRAINT", m_text);
    if (stream.getVersion() < 1320) {
        stream.expect("TAU");
        stream >> oldTau;
    }
    hkBool hasTwoBodies = true;
    if (stream.getVersion() >= 1330) {
        stream.expect("TWO_BODIED");
        stream >> hasTwoBodies;
    }
    hkRigidBody* bodyA;
    hkRigidBody* bodyB;
    stream.expect("RIGID_BODY_A");
    stream >> m_text;
    m_bodyA = m_solver->getSubspace()->findRigidBody(m_text);
    if (!m_bodyA || !(bodyA = m_bodyA->getRigidBody())) {
        char message[200];
        hkString::sprintf(message, "Unknown Rigidbody in Point to Point: %s", m_name);
        skipSection(message, stream, "END_CONSTRAINT", log, false);
        return;
    }
    hkVector4 pivotA;
    stream.expect("LOCAL_POINT_A");
    stream >> pivotA;
    transform.transformVector(pivotA);
    if (hasTwoBodies) {
        stream.expect("RIGID_BODY_B");
        stream >> m_text;
        m_bodyB = m_solver->getSubspace()->findRigidBody(m_text);
        if (!m_bodyB || !(bodyB = m_bodyB->getRigidBody())) {
            char message[200];
            hkString::sprintf(message, "Unknown Rigidbody in Point to Point: %s", m_name);
            skipSection(message, stream, "END_CONSTRAINT", log, false);
            return;
        }
    } else {
        bodyB = m_solver->getSubspace()->getWorld()->getHavokWorld()->getFixedRigidBody();
    }
    hkVector4 pivotB;
    stream.expect("LOCAL_POINT_B");
    stream >> pivotB;
    transform.transformVector(pivotB);
    hkBallAndSocketConstraint::Cinfo cinfo;
    pivotA.setTransformedPoint(m_bodyA->getTransform(), pivotA);
    if (m_bodyB) {
        pivotB.setTransformedPoint(m_bodyB->getTransform(), pivotB);
    }
    cinfo.m_bodyA = bodyA;
    cinfo.m_bodyB = bodyB;
    int i;
    for (i = 0; i < 4; i++) {
        cinfo.m_pivotInA(i) = pivotA(i);
    }
    for (i = 0; i < 4; i++) {
        cinfo.m_pivotInB(i) = pivotB(i);
    }
    m_constraint = new hkBallAndSocketConstraint(cinfo);
    if (stream.getVersion() >= 1370) {
        stream.expect("IS_BREAKABLE");
        stream >> isBreakable;
        if (isBreakable) {
            stream.expect("LINEAR_STRENGTH");
            stream >> linearStrength;
            stream.expect("ANGULAR_STRENGTH");
            stream >> angularStrength;
            if (stream.getVersion() < 2000) {
                char message[200];
                hkString::sprintf(message,
                    "Havok 2 breakable constraint has only one tolerance value, "
                    "this will be taken from the "
                    "linear strength parameter: %f.",
                    linearStrength);
                log.addMessage(message);
            }
            hkWorld* world = m_solver->getSubspace()->getWorld()->getHavokWorld();
            setBreakableConstraint(new hkBreakableConstraint(m_constraint, world));
            m_breakableConstraint->setBreakingForce(linearStrength);
        }
        stream.expect("STRENGTH");
        stream >> strength;
        stream.expect("TAU");
        stream >> tau;
    }
    m_constraint->setName(getName().getText());
    stream.expect("END_CONSTRAINT");
    log.leaveSection();
}
