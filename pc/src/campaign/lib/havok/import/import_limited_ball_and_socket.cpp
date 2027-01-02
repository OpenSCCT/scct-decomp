// import_limited_ball_and_socket.cpp -- reads a ball and socket joint with limits from a Havok 1
// .hke file
//
// The names of the functions are invented.
#include "../rigid_body.h"
#include "import_limited_ball_and_socket.h"
#include "import_rigid_body.h"
#include "import_subspace.h"
#include "import_world.h"

// Constructor.
hkImportLimitedBallAndSocket::hkImportLimitedBallAndSocket(hkImportConstraintSolver* solver) : hkImportConstraint(solver)
{
    makeName();
    unk_f4 = 0;
    m_bodyA = 0;
    m_bodyB = 0;
    m_pivotA = -1;
    m_pivotB = -1;
    m_basisA = -1;
    m_basisB = -1;
    m_limits[0] = -1;
    m_limits[1] = -1;
    m_limits[2] = -1;
}

// What the file calls the object.
const char* hkImportLimitedBallAndSocket::getTypeName() const
{
    return "PointToPoint";
}

// How many there were so far. Nothing counts them.
int hkImportLimitedBallAndSocket::getCount() const
{
    return s_count;
}

// The constraint that was made from the file.
hkConstraint* hkImportLimitedBallAndSocket::getConstraint() const
{
    return m_constraint;
}

// Destructor.
hkImportLimitedBallAndSocket::~hkImportLimitedBallAndSocket()
{
    if (unk_f4) {
        unk_f4->removeReference();
        unk_f4 = 0;
    }
}

// Makes the reader when the type is its own.
hkImportConstraint* hkLimitedBallAndSocketImporter::create(
    const hkImportToken& type, hkImportConstraintSolver* solver, hkImportLog& log)
{
    if (type == "LimitedPointToPoint") {
        return new hkImportLimitedBallAndSocket(solver);
    }
    return 0;
}

// Reads the constraint.
void hkImportLimitedBallAndSocket::read(hkImportStream& stream, hkImportLog& log)
{
    hkReal strength = 0.0f;
    hkReal tau = 0.0f;
    hkReal oldTau = 0.0f;
    const hkImportTransform& transform = m_solver->getSubspace()->getWorld()->getTransform();
    hkBool isBreakable = false;
    hkReal linearStrength = 0.0f;
    hkReal angularStrength = 0.0f;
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
    hkQuaternion rotationA;
    stream.expect("LOCAL_POS_A");
    stream >> pivotA;
    transform.transformVector(pivotA);
    stream.expect("LOCAL_ROT_A");
    stream >> rotationA;
    transform.transformRotation(rotationA);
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
    hkQuaternion rotationB;
    stream.expect("LOCAL_POS_B");
    stream >> pivotB;
    transform.transformVector(pivotB);
    stream.expect("LOCAL_ROT_B");
    stream >> rotationB;
    transform.transformRotation(rotationB);
    hkReal twistMin;
    hkReal twistMax;
    hkReal parallelMin;
    hkReal parallelMax;
    hkReal perpendicularMin;
    hkReal perpendicularMax;
    stream.expect("TWIST_MIN");
    stream >> twistMin;
    stream.expect("TWIST_MAX");
    stream >> twistMax;
    transform.transformLimits(twistMin, twistMax);
    stream.expect("PARALLEL_MIN");
    stream >> parallelMin;
    stream.expect("PARALLEL_MAX");
    stream >> parallelMax;
    transform.transformLimits(parallelMin, parallelMax);
    stream.expect("PERPENDICULAR_MIN");
    stream >> perpendicularMin;
    stream.expect("PERPENDICULAR_MAX");
    stream >> perpendicularMax;
    transform.transformLimits(perpendicularMin, perpendicularMax);
    hkVector4 minimum(twistMin, parallelMin, perpendicularMin);
    hkVector4 maximum(twistMax, parallelMax, perpendicularMax);
    transform.transformVector(minimum);
    transform.transformVector(maximum);
    for (int i = 0; i < 3; i++) {
        if (minimum(i) > maximum(i)) {
            hkReal swapped = minimum(i);
            minimum(i) = maximum(i);
            maximum(i) = swapped;
        }
    }
    hkTransform frameA(rotationA, pivotA);
    hkTransform frameB(rotationB, pivotB);
    hkTransform frameInBodyA;
    frameInBodyA.setMul(m_bodyA->getTransform(), frameA);
    hkTransform frameInBodyB = frameB;
    if (m_bodyB) {
        frameInBodyB.setMul(m_bodyB->getTransform(), frameB);
    }
    m_constraint = new hkGenericConstraint(bodyA, bodyB);
    hkGenericConstraintBuilder builder;
    builder.begin(m_constraint);
    m_pivotA = builder.setPivotA(frameInBodyA.m_translation);
    m_pivotB = builder.setPivotB(frameInBodyB.m_translation);
    builder.constrainAllLinear();
    m_basisA = builder.setAngularBasisA(frameInBodyA.m_rotation);
    m_basisB = builder.setAngularBasisB(frameInBodyB.m_rotation);
    m_limits[0] = builder.setAngularLimit(0, minimum(0), maximum(0));
    m_limits[1] = builder.setAngularLimit(1, minimum(1), maximum(1));
    m_limits[2] = builder.setAngularLimit(2, minimum(2), maximum(2));
    builder.end();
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
    getConstraint()->setName(getName().getText());
    stream.expect("END_CONSTRAINT");
    log.leaveSection();
}
