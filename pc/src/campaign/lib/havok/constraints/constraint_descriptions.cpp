// constraint_descriptions.cpp -- what the library knows about its joints
//
// Each class hands five functions and a list of members to its description. The names of the members are the
// library's.
#include "../cinfo_functions.h"
#include "hinge_joint.h"
#include "limited_hinge_joint.h"
#include "path_joint.h"
#include "prismatic_joint.h"
#include "ragdoll_joint.h"
#include "stiff_spring_joint.h"
#include "wheel_joint.h"

// Constructor of the construction record: a hinge whose motor is on and is not there yet.
hkPoweredHingeConstraint::Cinfo::Cinfo()
{
    m_motor = 0;
    m_ignoreLimits = true;
    m_motorActive = true;
}

// Returns the description of the class.
const hkClass* hkPoweredHingeConstraint::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: no limits and no friction.
hkPrismaticConstraint::Cinfo::Cinfo()
{
    m_pivotInA.setZero();
    m_pivotInB.setZero();
    m_shaftInA.setZero();
    m_shaftInB.setZero();
    m_perpToShaftInB.setZero();
    m_BtoAoffsetRotation.setIdentity();
    m_minLimit = -3.40282347e+38f;
    m_maxLimit = 3.40282347e+38f;
    m_maxFrictionForce = 0.0f;
}

// Returns the description of the class.
const hkClass* hkPrismaticConstraint::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: two points that lie on each other.
hkStiffSpringConstraint::Cinfo::Cinfo()
{
    m_pivotInA.setZero();
    m_pivotInB.setZero();
    m_springLength = 0.0f;
}

// Returns the description of the class.
const hkClass* hkStiffSpringConstraint::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: no motors, and the target frame is that of body B.
hkPoweredRagdollConstraint::Cinfo::Cinfo()
{
    m_twistMotor = 0;
    m_coneMotor = 0;
    m_planeMotor = 0;
    m_autoComputeTargetFrameB = true;
    m_targetFrameAinB.setIdentity();
}

// Returns the description of the class.
const hkClass* hkPoweredRagdollConstraint::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: a spring without strength that moves half a unit each way.
hkWheelConstraint::Cinfo::Cinfo()
{
    m_pivotInA.setZero();
    m_pivotInB.setZero();
    m_steeringAxisInB.setZero();
    m_perpToSteeringAxisInB.setZero();
    m_axleInA.setZero();
    m_referenceAxleInB.setZero();
    m_suspensionAxisInB.setZero();
    m_perpToSuspensionAxisInB.setZero();
    m_suspensionMinLimit = -0.5f;
    m_suspensionMaxLimit = 0.5f;
    m_suspensionStrength = 0.0f;
    m_suspensionDamping = 0.0f;
}

// Returns the description of the class.
const hkClass* hkWheelConstraint::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: narrow limits and no friction.
hkRagdollConstraint::Cinfo::Cinfo()
{
    m_pivotInA.setZero();
    m_pivotInB.setZero();
    m_planeAxisInA.setZero();
    m_planeAxisInB.setZero();
    m_twistAxisInA.setZero();
    m_twistAxisInB.setZero();
    m_coneMinAngle = 1.0f;
    m_planeMinAngle = -0.025f;
    m_planeMaxAngle = 0.025f;
    m_twistMinAngle = -0.5236f;
    m_twistMaxAngle = 0.5236f;
    m_maxFrictionTorque = 0.0f;
}

// Returns the description of the class.
const hkClass* hkRagdollConstraint::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: no path, every turn allowed.
hkPointToPathConstraint::Cinfo::Cinfo()
{
    m_angularConstrainedDOF = CONSTRAIN_ORIENTATION_NONE;
    m_path = 0;
    m_maxFrictionForce = 0.0f;
    for (int i = 0; i < 2; i++) {
        m_transform_OS_KS[i].setIdentity();
    }
}

// Returns the description of the class.
const hkClass* hkPointToPathConstraint::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: a whole turn and no friction.
hkLimitedHingeConstraint::Cinfo::Cinfo()
{
    m_pivotInA.setZero();
    m_pivotInB.setZero();
    m_axleInA.setZero();
    m_axleInB.setZero();
    m_perpToAxleInA1.setZero();
    m_perpToAxleInA2.setZero();
    m_perpToFreeAxisInB.setZero();
    m_minAngle = -3.14159265f;
    m_maxAngle = 3.14159265f;
    m_maxFrictionTorque = 0.0f;
}

// Returns the description of the class.
const hkClass* hkLimitedHingeConstraint::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: nothing is set yet.
hkHingeConstraint::Cinfo::Cinfo()
{
    m_pivotInA.setZero();
    m_pivotInB.setZero();
    m_axleInB.setZero();
    m_perpToAxleInA1.setZero();
    m_perpToAxleInA2.setZero();
}

// Returns the description of the class.
const hkClass* hkHingeConstraint::getClass() const
{
    return &s_class;
}

// The five functions of each class.
template struct hkCinfoFunctionsOf<hkPoweredHingeConstraint>;
template struct hkCinfoFunctionsOf<hkPrismaticConstraint>;
template struct hkCinfoFunctionsOf<hkStiffSpringConstraint>;
template struct hkCinfoFunctionsOf<hkPoweredRagdollConstraint>;
template struct hkCinfoFunctionsOf<hkWheelConstraint>;
template struct hkCinfoFunctionsOf<hkRagdollConstraint>;
template struct hkCinfoFunctionsOf<hkPointToPathConstraint>;
template struct hkCinfoFunctionsOf<hkLimitedHingeConstraint>;
template struct hkCinfoFunctionsOf<hkHingeConstraint>;
