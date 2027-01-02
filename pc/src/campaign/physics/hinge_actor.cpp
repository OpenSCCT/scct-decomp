// hinge_actor.cpp -- the actor that holds two bodies together by a hinge, and the motor of the
// hinge
//
// Members carry the names of the script class. The functions of this file that are no slots of the
// vtable have invented names.
#include "constraint_actors.h"

FLOAT DegreesToRadians(FLOAT Degrees);                          // 0x3f8470

// Turns angles of the script, 65535 a turn, into radians.
#define ANGLE_TO_RADIANS ((FLOAT)(2.f * PI / 65535.f))
#define MOTOR_INVERSE_SPRING_CONSTANT 1.e-5f

// A motor that turns at one speed, whatever it costs. The name is invented.
class hkSteadyVelocityMotor : public hkVelocityMotor {
public:
    hkSteadyVelocityMotor(const Cinfo &cinfo);
    virtual void calcForces(const hkMotorInput &input, hkMotorOutput &output);
};

// hkSteadyVelocityMotor: the constructor
hkSteadyVelocityMotor::hkSteadyVelocityMotor(const Cinfo &cinfo) : hkVelocityMotor(cinfo)
{
}

// hkSteadyVelocityMotor::calcForces: asks for the speed with the same force in both directions.
void hkSteadyVelocityMotor::calcForces(const hkMotorInput &input, hkMotorOutput &output)
{
    output.m_targetVelocity = input.m_timeStepFactor * m_velocityTarget;
    output.m_minForce = m_maxForce;
    output.m_maxForce = m_maxForce;
}

// VIEW: hkCountedObject::removeReference, which the compiler writes out here
__forceinline void ReleaseReference(hkCountedObject *Object)
{
    --Object->m_referenceCount;
    if (Object->m_referenceCount == 0)
        delete Object;
}

// Whether the motor is of the kind that the script values ask for.
static bool IsMotorUpToDate(AEHkHingeConstraint *Hinge, hkMotorController *Motor)
{
    if (!Motor && Hinge->hkHingeType == HKHT_Normal)
        return true;
    const hkClass *Class = Motor->getClass();
    return (Class == &hkSpringDamperMotor::s_class && Hinge->hkHingeType == HKHT_Controlled
               && Hinge->hkHingeMotorType == 0)
        || (Class == &hkStrongestMotor::s_class && Hinge->hkHingeType == HKHT_Controlled
            && Hinge->hkHingeMotorType != 0)
        || (Class == &hkVelocityMotor::s_class && Hinge->hkHingeType == HKHT_Motorized);
}

// Gives the script values to a motor.
static void UpdateMotor(AEHkHingeConstraint *Hinge, hkMotorController *Motor)
{
    if (Motor->getClass() == &hkSpringDamperMotor::s_class) {
        hkSpringDamperMotor::Cinfo Info;
        ((hkSpringDamperMotor *)Motor)->getCinfo(Info);
        Info.m_targetPosition
            = (Hinge->hkUseDesiredAngleB ? Hinge->hkDesiredAngleB : Hinge->hkDesiredAngleA)
            * ANGLE_TO_RADIANS;
        Info.m_maxForce = Hinge->hkMaxForce;
        Info.m_damping = Hinge->hkMotorDamping;
        ((hkSpringDamperMotor *)Motor)->updateFromCinfo(Info);
    } else if (Motor->getClass() == &hkStrongestMotor::s_class) {
        hkStrongestMotor::Cinfo Info;
        ((hkStrongestMotor *)Motor)->getCinfo(Info);
        Info.m_targetPosition
            = (Hinge->hkUseDesiredAngleB ? Hinge->hkDesiredAngleB : Hinge->hkDesiredAngleA)
            * ANGLE_TO_RADIANS;
        Info.m_maxForce = Hinge->hkMaxForce;
        ((hkStrongestMotor *)Motor)->updateFromCinfo(Info);
    } else if (Motor->getClass() == &hkBlendingMotor::s_class) {
        hkBlendingMotor::Cinfo Info;
        ((hkBlendingMotor *)Motor)->getCinfo(Info);
        Info.m_targetPosition
            = (Hinge->hkUseDesiredAngleB ? Hinge->hkDesiredAngleB : Hinge->hkDesiredAngleA)
            * ANGLE_TO_RADIANS;
        Info.m_maxForce = Hinge->hkMaxForce;
        Info.m_damping = Hinge->hkMotorDamping;
        ((hkBlendingMotor *)Motor)->updateFromCinfo(Info);
    } else if (Motor->getClass() == &hkVelocityMotor::s_class) {
        hkVelocityMotor::Cinfo Info;
        ((hkVelocityMotor *)Motor)->getCinfo(Info);
        Info.m_velocityTarget = Hinge->hkDesiredAngVel * ANGLE_TO_RADIANS;
        Info.m_maxForce = Hinge->hkMaxForce;
        ((hkVelocityMotor *)Motor)->updateFromCinfo(Info);
    }
}

// Makes the motor that the script values ask for, or none.
static hkMotorController *CreateMotor(AEHkHingeConstraint *Hinge)
{
    if (Hinge->hkHingeType == HKHT_Controlled) {
        if (Hinge->hkHingeMotorType == 0) {
            hkSpringDamperMotor::Cinfo Info;
            Info.m_targetPosition
                = (Hinge->hkUseDesiredAngleB ? Hinge->hkDesiredAngleB : Hinge->hkDesiredAngleA)
                * ANGLE_TO_RADIANS;
            Info.m_invSpringConstant = MOTOR_INVERSE_SPRING_CONSTANT;
            Info.m_maxForce = Hinge->hkMaxForce;
            Info.m_damping = Hinge->hkMotorDamping;
            return new hkSpringDamperMotor(Info);
        } else {
            hkStrongestMotor::Cinfo Info;
            Info.m_targetPosition
                = (Hinge->hkUseDesiredAngleB ? Hinge->hkDesiredAngleB : Hinge->hkDesiredAngleA)
                * ANGLE_TO_RADIANS;
            Info.m_maxForce = Hinge->hkMaxForce;
            return new hkStrongestMotor(Info);
        }
    } else if (Hinge->hkHingeType != HKHT_Normal) {
        hkVelocityMotor::Cinfo Info;
        Info.m_velocityTarget = Hinge->hkDesiredAngVel * ANGLE_TO_RADIANS;
        Info.m_maxForce = Hinge->hkMaxForce;
        return new hkSteadyVelocityMotor(Info);
    }
    return 0;
}

// AEHkHingeConstraint::UpdateMotorTarget: gives the speed or the angle of the script to the motor.
void AEHkHingeConstraint::UpdateMotorTarget()
{
    WakeBodies();
    hkPoweredHingeConstraint::Cinfo Info;
    hkPoweredHingeConstraint *Joint = (hkPoweredHingeConstraint *)GetJoint();
    if (Joint) {
        Joint->getCinfo(Info);
        if (Info.m_motor)
            UpdateMotor(this, Info.m_motor);
    }
}

// AEHkHingeConstraint::InitConstraint: makes the hinge and its motor. Slot 31 of the vtable.
bool AEHkHingeConstraint::InitConstraint(UBOOL bForceEditor)
{
    if (!AEHkConstraint::InitConstraint(0))
        return false;
    if (!GIsEditor && !hkConstraintPtr) {
        hkPoweredHingeConstraint::Cinfo Info;
        Info.m_bodyA = GetBodyA();
        Info.m_bodyB = GetBodyB();
        if (!Info.m_bodyA || !Info.m_bodyB || Info.m_bodyA == Info.m_bodyB)
            return false;
        if (AutoComputeLocals)
            ComputeLocals();
        hkVector4 AxisA, AxisB, PerpA, PerpB;
        ToHavokVector(LocalPosA, HAVOK_SCALE, Info.m_pivotInA);
        ToHavokVector(LocalPosB, HAVOK_SCALE, Info.m_pivotInB);
        ToHavokVector(LocalAxisA, 1.0f, AxisA);
        ToHavokVector(LocalAxisB, 1.0f, AxisB);
        ToHavokVector(LocalPerpAxisA, 1.0f, PerpA);
        ToHavokVector(LocalPerpAxisB, 1.0f, PerpB);
        Info.setInBodySpace((hkRigidBody *)Info.m_bodyA, (hkRigidBody *)Info.m_bodyB,
            Info.m_pivotInA, Info.m_pivotInB, AxisA, AxisB, PerpA, PerpB);
        Info.m_minAngle = DegreesToRadians(hkMinAngle);
        Info.m_maxAngle = DegreesToRadians(hkMaxAngle);
        Info.m_maxFrictionTorque = hkMaxFrictionTorque;
        Info.m_ignoreLimits = hkMinAngle == 0 && hkMaxAngle == 0 && hkMaxFrictionTorque == 0.f;
        Info.m_motor = CreateMotor(this);
        hkPoweredHingeConstraint *Joint = new hkPoweredHingeConstraint(Info);
        if (Info.m_motor) {
            Joint->setMotorActive(hkHingeType != HKHT_Normal);
            ReleaseReference(Info.m_motor);
        }
        hkConstraintPtr = Joint;
        AddConstraint();
    }
    return true;
}

// AEHkHingeConstraint::UpdateConstraintDetails: gives the values of the script to the hinge and its
// motor.
void AEHkHingeConstraint::UpdateConstraintDetails()
{
    WakeBodies();
    if (AutoComputeLocals)
        ComputeLocals();
    hkPoweredHingeConstraint::Cinfo Info;
    hkPoweredHingeConstraint *Joint = (hkPoweredHingeConstraint *)GetJoint();
    if (Joint) {
        Joint->getCinfo(Info);
        hkVector4 AxisA, AxisB, PerpA, PerpB;
        SetHavokVector(Info.m_pivotInA, LocalPosA, HAVOK_SCALE);
        SetHavokVector(Info.m_pivotInB, LocalPosB, HAVOK_SCALE);
        SetHavokVector(AxisA, LocalAxisA, 1.0f);
        SetHavokVector(AxisB, LocalAxisB, 1.0f);
        SetHavokVector(PerpA, LocalPerpAxisA, 1.0f);
        SetHavokVector(PerpB, LocalPerpAxisB, 1.0f);
        Info.setInBodySpace((hkRigidBody *)Info.m_bodyA, (hkRigidBody *)Info.m_bodyB,
            Info.m_pivotInA, Info.m_pivotInB, AxisA, AxisB, PerpA, PerpB);
        if (!IsMotorUpToDate(this, Info.m_motor))
            Info.m_motor = CreateMotor(this);
        else if (Info.m_motor)
            UpdateMotor(this, Info.m_motor);
        Joint->updateFromCinfo(Info);
        Joint->setMotorActive(hkHingeType != HKHT_Normal);
        UpdateStrength();
    }
}
