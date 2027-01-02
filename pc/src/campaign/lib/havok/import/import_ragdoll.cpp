// import_ragdoll.cpp -- reads the joint of a limb from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "../rigid_body.h"
#include "import_ragdoll.h"
#include "import_rigid_body.h"
#include "import_subspace.h"
#include "import_world.h"

// Constructor.
hkImportRagdoll::hkImportRagdoll(hkImportConstraintSolver* solver) : hkImportConstraint(solver)
{
    makeName();
    m_constraint = 0;
    m_referenceBody = 0;
    m_attachedBody = 0;
}

// What the file calls the object.
const char* hkImportRagdoll::getTypeName() const
{
    return "Ragdoll";
}

// How many there were so far. Nothing counts them.
int hkImportRagdoll::getCount() const
{
    return s_count;
}

// The constraint that was made from the file.
hkConstraint* hkImportRagdoll::getConstraint() const
{
    return m_constraint;
}

// Destructor.
hkImportRagdoll::~hkImportRagdoll()
{
    if (m_constraint) {
        m_constraint->removeReference();
        m_constraint = 0;
    }
}

// Makes the reader when the type is its own.
hkImportConstraint* hkRagdollImporter::create(
    const hkImportToken& type, hkImportConstraintSolver* solver, hkImportLog& log)
{
    if (type == "Ragdoll") {
        return new hkImportRagdoll(solver);
    }
    return 0;
}

// Reads the constraint.
void hkImportRagdoll::read(hkImportStream& stream, hkImportLog& log)
{
    hkReal strength = 0.0f;
    hkReal tau = 0.0f;
    hkReal friction = 0.0f;
    hkBool hasTwoBodies = true;
    hkBool isBreakable = false;
    hkReal linearStrength = 0.0f;
    hkReal angularStrength = 0.0f;
    const hkImportTransform& transform = m_solver->getSubspace()->getWorld()->getTransform();
    stream >> m_text;
    setName(m_text);
    log.enterSection("RAGDOLL CONSTRAINT", m_name);
    if (stream.getVersion() >= 1330) {
        stream.expect("TWO_BODIED");
        stream >> hasTwoBodies;
    }
    hkRigidBody* referenceBody;
    hkRigidBody* attachedBody;
    if (hasTwoBodies) {
        stream.expect("RIGID_BODY_REFERENCE");
        stream >> m_text;
        m_referenceBody = m_solver->getSubspace()->findRigidBody(m_text);
        if (!m_referenceBody || !(referenceBody = m_referenceBody->getRigidBody())) {
            char message[200];
            hkString::sprintf(message, "Unknown Reference Rigidbody in Ragdoll: %s", m_name);
            skipSection(message, stream, "END_CONSTRAINT", log, false);
            return;
        }
    } else {
        referenceBody = m_solver->getSubspace()->getWorld()->getHavokWorld()->getFixedRigidBody();
    }
    stream.expect("RIGID_BODY_ATTACHED");
    stream >> m_text;
    m_attachedBody = m_solver->getSubspace()->findRigidBody(m_text);
    if (!m_attachedBody || !(attachedBody = m_attachedBody->getRigidBody())) {
        char message[200];
        hkString::sprintf(message, "Unknown Attached Rigidbody in Ragdoll: %s", m_name);
        skipSection(message, stream, "END_CONSTRAINT", log, false);
        return;
    }
    hkVector4 pivot;
    hkVector4 twistAxis;
    hkVector4 planeAxis;
    hkVector4 twistInReference;
    hkVector4 sideInReference;
    hkVector4 planeInReference;
    hkVector4 pivotInReference;
    hkVector4 twistInAttached;
    hkVector4 sideInAttached;
    hkVector4 planeInAttached;
    hkVector4 pivotInAttached;
    if (stream.getVersion() >= 1370) {
        stream.expect("CS_TO_REF_TM_COL0");
        stream >> twistInReference;
        transform.transformVector(twistInReference);
        stream.expect("CS_TO_REF_TM_COL1");
        stream >> sideInReference;
        stream.expect("CS_TO_REF_TM_COL2");
        stream >> planeInReference;
        transform.transformVector(planeInReference);
        stream.expect("CS_TO_REF_TM_COL3");
        stream >> pivotInReference;
        transform.transformVector(pivotInReference);
        stream.expect("CS_TO_ATT_TM_COL0");
        stream >> twistInAttached;
        transform.transformVector(twistInAttached);
        stream.expect("CS_TO_ATT_TM_COL1");
        stream >> sideInAttached;
        stream.expect("CS_TO_ATT_TM_COL2");
        stream >> planeInAttached;
        transform.transformVector(planeInAttached);
        stream.expect("CS_TO_ATT_TM_COL3");
        stream >> pivotInAttached;
        transform.transformVector(pivotInAttached);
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
        stream.expect("WORLD_PIVOT_POINT");
        stream >> pivot;
        transform.transformVector(pivot);
        stream.expect("TWIST_AXIS");
        stream >> twistAxis;
        transform.transformVector(twistAxis);
        stream.expect("PLANE_AXIS");
        stream >> planeAxis;
        transform.transformVector(planeAxis);
        pivotInReference.setInverseTransformed(referenceBody->getTransform(), pivot);
        pivotInAttached.setInverseTransformed(attachedBody->getTransform(), pivot);
        twistInReference.setInverseRotated(referenceBody->getRotation(), twistAxis);
        twistInAttached.setInverseRotated(attachedBody->getRotation(), twistAxis);
        planeInReference.setInverseRotated(referenceBody->getRotation(), planeAxis);
        planeInAttached.setInverseRotated(attachedBody->getRotation(), planeAxis);
    }
    hkReal twistMin;
    hkReal twistMax;
    hkReal coneMin;
    hkReal coneMax;
    hkReal planeMin;
    hkReal planeMax;
    stream.expect("TWIST_MIN");
    stream >> twistMin;
    stream.expect("TWIST_MAX");
    stream >> twistMax;
    transform.transformLimits(twistMin, twistMax);
    stream.expect("CONE_MIN");
    stream >> coneMin;
    stream.expect("CONE_MAX");
    stream >> coneMax;
    transform.transformLimits(coneMin, coneMax);
    stream.expect("PLANE_MIN");
    stream >> planeMin;
    stream.expect("PLANE_MAX");
    stream >> planeMax;
    if (stream.getVersion() >= 2000) {
        stream.expect("FRICTION");
        stream >> friction;
    }
    // Havok 2 has a cone of the same size on all sides: turn the axis to its middle.
    hkReal coneMiddle = (coneMax + coneMin) * 0.5f;
    hkReal coneAngle = (coneMax - coneMin) * 0.5f;
    if (hkMath::fabs(coneMiddle) > 0.001f) {
        hkQuaternion turn(planeInReference, -coneMiddle);
        twistInReference.setRotated(turn, twistInReference);
    }
    hkRagdollConstraint::Cinfo cinfo;
    cinfo.m_coneMinAngle = (hkReal)cos(coneAngle);
    cinfo.m_planeMinAngle = (hkReal)sin(planeMin);
    cinfo.m_planeMaxAngle = (hkReal)sin(planeMax);
    cinfo.m_twistMinAngle = twistMin;
    cinfo.m_twistMaxAngle = twistMax;
    cinfo.m_maxFrictionTorque = friction;
    hkTransform attachedTransform = m_attachedBody->getTransform();
    hkTransform referenceTransform;
    if (m_referenceBody) {
        referenceTransform = m_referenceBody->getTransform();
    } else {
        referenceTransform.setIdentity();
    }
    pivotInReference.setTransformedPoint(referenceTransform, pivotInReference);
    pivotInAttached.setTransformedPoint(attachedTransform, pivotInAttached);
    planeInReference.setRotated(referenceTransform.m_rotation, planeInReference);
    planeInAttached.setRotated(attachedTransform.m_rotation, planeInAttached);
    twistInReference.setRotated(referenceTransform.m_rotation, twistInReference);
    twistInAttached.setRotated(attachedTransform.m_rotation, twistInAttached);
    cinfo.setInBodySpace(attachedBody, referenceBody, pivotInAttached, pivotInReference,
        planeInAttached,
        planeInReference, twistInAttached, twistInReference);
    m_constraint = new hkRagdollConstraint(cinfo);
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
