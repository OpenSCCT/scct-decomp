// import_hinge.cpp -- reads a hinge from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "../rigid_body.h"
#include "import_hinge.h"
#include "import_rigid_body.h"
#include "import_subspace.h"
#include "import_world.h"

// Constructor.
hkImportHinge::hkImportHinge(hkImportConstraintSolver* solver) : hkImportConstraint(solver)
{
    makeName();
    m_constraint = 0;
    m_limitedConstraint = 0;
    m_isLimited = false;
    m_bodyA = 0;
    m_bodyB = 0;
}

// What the file calls the object.
const char* hkImportHinge::getTypeName() const
{
    return "Hinge";
}

// How many there were so far. Nothing counts them.
int hkImportHinge::getCount() const
{
    return s_count;
}

// The constraint that was made from the file.
hkConstraint* hkImportHinge::getConstraint() const
{
    if (m_isLimited) {
        return m_limitedConstraint;
    }
    return m_constraint;
}

// Destructor.
hkImportHinge::~hkImportHinge()
{
    if (m_constraint) {
        m_constraint->removeReference();
        m_constraint = 0;
    }
    if (m_limitedConstraint) {
        m_limitedConstraint->removeReference();
        m_limitedConstraint = 0;
    }
}

// Makes the reader when the type is its own.
hkImportConstraint* hkHingeImporter::create(
    const hkImportToken& type, hkImportConstraintSolver* solver, hkImportLog& log)
{
    if (type == "Hinge") {
        return new hkImportHinge(solver);
    }
    return 0;
}

// Reads the constraint.
void hkImportHinge::read(hkImportStream& stream, hkImportLog& log)
{
    hkReal strength = 0.0f;
    hkReal tau = 0.0f;
    hkReal linearStrength = 0.0f;
    hkReal angularStrength = 0.0f;
    hkBool isBreakable = false;
    hkBool hasTwoBodies = true;
    const hkImportTransform& transform = m_solver->getSubspace()->getWorld()->getTransform();
    stream >> m_text;
    setName(m_text);
    log.enterSection("HINGE CONSTRAINT", m_text);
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
        hkString::sprintf(message, "Unknown Rigidbody in Hinge: %s", m_name);
        skipSection(message, stream, "END_CONSTRAINT", log, false);
        return;
    }
    if (hasTwoBodies) {
        stream.expect("RIGID_BODY_B");
        stream >> m_text;
        m_bodyB = m_solver->getSubspace()->findRigidBody(m_text);
        if (!m_bodyB || !(bodyB = m_bodyB->getRigidBody())) {
            char message[200];
            hkString::sprintf(message, "Unknown Rigidbody in Hinge: %s", m_name);
            skipSection(message, stream, "END_CONSTRAINT", log, false);
            return;
        }
    } else {
        bodyB = m_solver->getSubspace()->getWorld()->getHavokWorld()->getFixedRigidBody();
    }
    hkVector4 pivotA;
    hkVector4 pivotB;
    hkVector4 axleA;
    hkVector4 axleB;
    hkVector4 perpToAxleA;
    hkVector4 perpToAxleB;
    hkVector4 pivot;
    hkVector4 axle;
    hkReal minAngle;
    hkReal maxAngle;
    hkReal friction;
    if (stream.getVersion() >= 1370) {
        stream.expect("HINGE_POS_IN_A");
        stream >> pivotA;
        transform.transformVector(pivotA);
        stream.expect("HINGE_POS_IN_B");
        stream >> pivotB;
        transform.transformVector(pivotB);
        stream.expect("HINGE_DIR_IN_A");
        stream >> axleA;
        transform.transformVector(axleA);
        stream.expect("HINGE_DIR_IN_B");
        stream >> axleB;
        transform.transformVector(axleB);
        stream.expect("HINGE_DIR_PERP_IN_A");
        stream >> perpToAxleA;
        transform.transformVector(perpToAxleA);
        stream.expect("HINGE_DIR_PERP_IN_B");
        stream >> perpToAxleB;
        transform.transformVector(perpToAxleB);
        stream.expect("IS_BREAKABLE");
        stream >> isBreakable;
        if (isBreakable) {
            stream.expect("LINEAR_STRENGTH");
            stream >> linearStrength;
            stream.expect("ANGULAR_STRENGTH");
            stream >> angularStrength;
        }
        stream.expect("STRENGTH");
        stream >> strength;
        stream.expect("TAU");
        stream >> tau;
        hkReal lengthSquaredAxle = 0.0f;
        for (int i = 2; i >= 0; i--) {
            lengthSquaredAxle += axleA(i) * axleA(i);
        }
        axleA.setMul(lengthSquaredAxle != 0.0f ? 1.0f / (hkReal)sqrt(lengthSquaredAxle) : 0.0f);
        hkReal lengthSquaredPerp = 0.0f;
        for (i = 2; i >= 0; i--) {
            lengthSquaredPerp += perpToAxleA(i) * perpToAxleA(i);
        }
        perpToAxleA.setMul(lengthSquaredPerp != 0.0f ? 1.0f / (hkReal)sqrt(lengthSquaredPerp) : 0.0f);
    } else {
        stream.expect("WORLD_HINGE_POS");
        stream >> pivot;
        transform.transformVector(pivot);
        stream.expect("WORLD_HINGE_DIR");
        stream >> axle;
        transform.transformVector(axle);
    }
    pivotA.setTransformedPoint(m_bodyA->getTransform(), pivotA);
    axleA.setRotated(m_bodyA->getTransform().m_rotation, axleA);
    perpToAxleA.setRotated(m_bodyA->getTransform().m_rotation, perpToAxleA);
    if (m_bodyB) {
        pivotB.setTransformedPoint(m_bodyB->getTransform(), pivotB);
        axleB.setRotated(m_bodyB->getTransform().m_rotation, axleB);
        perpToAxleB.setRotated(m_bodyB->getTransform().m_rotation, perpToAxleB);
    }
    stream.expect("IS_LIMITED");
    stream >> m_isLimited;
    if (m_isLimited) {
        stream.expect("LIMIT_MIN_ANGLE");
        stream >> minAngle;
        stream.expect("LIMIT_MAX_ANGLE");
        stream >> maxAngle;
        transform.transformLimits(minAngle, maxAngle);
        stream.expect("LIMIT_FRICTION");
        stream >> friction;
        hkLimitedHingeConstraint::Cinfo cinfo;
        if (stream.getVersion() >= 1370) {
            cinfo.setInBodySpace(bodyA, bodyB, pivotA, pivotB, axleA, axleB, perpToAxleA,
                perpToAxleB);
            cinfo.m_maxFrictionTorque = friction;
            m_limitedConstraint = new hkLimitedHingeConstraint(cinfo);
        } else {
            cinfo.setInWorldSpace(bodyA, bodyB, pivot, axle);
            cinfo.m_maxFrictionTorque = friction;
            m_limitedConstraint = new hkLimitedHingeConstraint(cinfo);
        }
        m_limitedConstraint->m_maxAngle = maxAngle;
        m_limitedConstraint->m_minAngle = minAngle;
    } else {
        hkHingeConstraint::Cinfo cinfo;
        if (stream.getVersion() >= 1370) {
            cinfo.setInBodySpace(bodyA, bodyB, pivotA, pivotB, axleA, axleB);
        } else {
            cinfo.setInWorldSpace(bodyA, bodyB, pivot, axle);
        }
        m_constraint = new hkHingeConstraint(cinfo);
    }
    if (isBreakable) {
        if (stream.getVersion() < 2000) {
            char message[200];
            hkString::sprintf(message,
                "Havok 2 breakable constraint has only one tolerance value, "
                "this will be taken from the "
                "linear strength parameter: %f.",
                linearStrength);
            log.addMessage(message);
        }
        if (m_isLimited) {
            hkWorld* world = m_solver->getSubspace()->getWorld()->getHavokWorld();
            setBreakableConstraint(new hkBreakableConstraint(m_limitedConstraint, world));
        } else {
            hkWorld* world = m_solver->getSubspace()->getWorld()->getHavokWorld();
            setBreakableConstraint(new hkBreakableConstraint(m_constraint, world));
        }
        m_breakableConstraint->setBreakingForce(linearStrength);
    }
    getConstraint()->setName(getName().getText());
    stream.expect("END_CONSTRAINT");
    log.leaveSection();
}
