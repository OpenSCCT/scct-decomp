// import_wheel.cpp -- reads the joint of a wheel from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "../rigid_body.h"
#include "import_wheel.h"
#include "import_rigid_body.h"
#include "import_subspace.h"
#include "import_world.h"

// Constructor.
hkImportWheel::hkImportWheel(hkImportConstraintSolver* solver) : hkImportConstraint(solver)
{
    makeName();
    m_constraint = 0;
    m_chassis = 0;
    m_wheel = 0;
}

// What the file calls the object.
const char* hkImportWheel::getTypeName() const
{
    return "Wheel";
}

// How many there were so far. Nothing counts them.
int hkImportWheel::getCount() const
{
    return s_count;
}

// The constraint that was made from the file.
hkConstraint* hkImportWheel::getConstraint() const
{
    return m_constraint;
}

// Destructor.
hkImportWheel::~hkImportWheel()
{
    if (m_constraint) {
        m_constraint->removeReference();
        m_constraint = 0;
    }
}

// Makes the reader when the type is its own.
hkImportConstraint* hkWheelImporter::create(
    const hkImportToken& type, hkImportConstraintSolver* solver, hkImportLog& log)
{
    if (type == "Carwheel") {
        return new hkImportWheel(solver);
    }
    return 0;
}

// Reads the constraint.
void hkImportWheel::read(hkImportStream& stream, hkImportLog& log)
{
    hkReal strength = 0.0f;
    hkReal tau = 0.0f;
    hkReal linearStrength = 0.0f;
    hkReal angularStrength = 0.0f;
    hkBool hasTwoBodies = true;
    hkBool isBreakable = false;
    const hkImportTransform& transform = m_solver->getSubspace()->getWorld()->getTransform();
    stream >> m_text;
    setName(m_text);
    log.enterSection("Wheel CONSTRAINT", m_text);
    if (stream.getVersion() >= 1330) {
        stream.expect("TWO_BODIED");
        stream >> hasTwoBodies;
    }
    hkRigidBody* chassis;
    hkRigidBody* wheel;
    if (hasTwoBodies) {
        stream.expect("RIGID_BODY_CHASSIS");
        stream >> m_text;
        m_chassis = m_solver->getSubspace()->findRigidBody(m_text);
        if (!m_chassis || !(chassis = m_chassis->getRigidBody())) {
            char message[200];
            hkString::sprintf(message, "Unknown Chassis Rigidbody in Wheel Constraint: %s", m_name);
            skipSection(message, stream, "END_CONSTRAINT", log, false);
            return;
        }
    } else {
        chassis = m_solver->getSubspace()->getWorld()->getHavokWorld()->getFixedRigidBody();
    }
    stream.expect("RIGID_BODY_WHEEL");
    stream >> m_text;
    m_wheel = m_solver->getSubspace()->findRigidBody(m_text);
    if (!m_wheel || !(wheel = m_wheel->getRigidBody())) {
        char message[200];
        hkString::sprintf(message, "Unknown Wheel Rigidbody in Wheel Constraint: %s", m_name);
        skipSection(message, stream, "END_CONSTRAINT", log, false);
        return;
    }
    hkVector4 pivotInChassis;
    hkVector4 pivotInWheel;
    hkVector4 axleInChassis;
    hkVector4 axleInWheel;
    hkVector4 steeringInChassis;
    hkVector4 suspensionInChassis;
    if (stream.getVersion() >= 1370) {
        stream.expect("POINT_IN_CHASSIS");
        stream >> pivotInChassis;
        transform.transformVector(pivotInChassis);
        stream.expect("POINT_IN_WHEEL");
        stream >> pivotInWheel;
        transform.transformVector(pivotInWheel);
        stream.expect("HINGE_IN_CHASSIS");
        stream >> axleInChassis;
        transform.transformVector(axleInChassis);
        stream.expect("HINGE_IN_WHEEL");
        stream >> axleInWheel;
        transform.transformVector(axleInWheel);
        stream.expect("STEERING_IN_CHASSIS");
        stream >> steeringInChassis;
        transform.transformVector(steeringInChassis);
        stream.expect("SUSPENSION_IN_CHASSIS");
        stream >> suspensionInChassis;
        transform.transformVector(suspensionInChassis);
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
    } else {
        hkVector4 pivot;
        hkVector4 spinAxis;
        hkVector4 suspensionAxis;
        stream.expect("WORLD_CONSTRAINT_POS");
        stream >> pivot;
        stream.expect("WORLD_SPIN_AXIS");
        stream >> spinAxis;
        stream.expect("WORLD_SUSPENSION_AXIS");
        stream >> suspensionAxis;
    }
    hkReal suspensionMin;
    hkReal suspensionMax;
    hkReal suspensionFriction;
    hkReal spinVelocity;
    hkReal spinGain;
    hkReal spinFriction;
    stream.expect("SUSPENSION_MIN");
    stream >> suspensionMin;
    stream.expect("SUSPENSION_MAX");
    stream >> suspensionMax;
    stream.expect("SUSPENSION_FRICTION");
    stream >> suspensionFriction;
    stream.expect("SPIN_VELOCITY");
    stream >> spinVelocity;
    stream.expect("SPIN_GAIN");
    stream >> spinGain;
    stream.expect("SPIN_FRICTION");
    stream >> spinFriction;
    pivotInWheel.setTransformedPoint(m_wheel->getTransform(), pivotInWheel);
    axleInWheel.setRotated(m_wheel->getTransform().m_rotation, axleInWheel);
    if (m_chassis) {
        pivotInChassis.setTransformedPoint(m_chassis->getTransform(), pivotInChassis);
        axleInChassis.setRotated(m_chassis->getTransform().m_rotation, axleInChassis);
        suspensionInChassis.setRotated(m_chassis->getTransform().m_rotation, suspensionInChassis);
        steeringInChassis.setRotated(m_chassis->getTransform().m_rotation, steeringInChassis);
    }
    hkWheelConstraint::Cinfo cinfo;
    cinfo.setInBodySpace(wheel, chassis, pivotInWheel, pivotInChassis, axleInWheel, axleInChassis,
        suspensionInChassis, steeringInChassis);
    cinfo.m_suspensionMinLimit = suspensionMin;
    cinfo.m_suspensionMaxLimit = suspensionMax;
    m_constraint = new hkWheelConstraint(cinfo);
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
        hkWorld* world = m_solver->getSubspace()->getWorld()->getHavokWorld();
        setBreakableConstraint(new hkBreakableConstraint(m_constraint, world));
        m_breakableConstraint->setBreakingForce(linearStrength);
    }
    getConstraint()->setName(getName().getText());
    stream.expect("END_CONSTRAINT");
    log.leaveSection();
}

// Two more axes, square to the steering axis and to the axis of the spring.
void hkWheelConstraint::Cinfo::computePerpendiculars()
{
    m_perpToSteeringAxisInB.setCross(m_referenceAxleInB, m_steeringAxisInB);
    m_perpToSuspensionAxisInB.setPerpendicular(m_suspensionAxisInB);
    m_perpToSuspensionAxisInB.normalize3();
}

// Takes the axes as they lie in the bodies: A is the wheel, B is the chassis.
void hkWheelConstraint::Cinfo::setInBodySpace(hkRigidBody* bodyA, hkRigidBody* bodyB,
    const hkVector4& pivotA,
    const hkVector4& pivotB, const hkVector4& axleA, const hkVector4& axleB,
        const hkVector4& suspensionAxisB,
    const hkVector4& steeringAxisB)
{
    m_bodyA = bodyA;
    m_bodyB = bodyB;
    m_pivotInA = pivotA;
    m_pivotInB = pivotB;
    m_axleInA = axleA;
    m_referenceAxleInB = axleB;
    m_steeringAxisInB = steeringAxisB;
    m_suspensionAxisInB = suspensionAxisB;
    computePerpendiculars();
}
