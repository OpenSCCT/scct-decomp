// motors.h -- the motors that the library brings along for powered joints
//
// The class names and the members of the construction records are names in the library's class table (0x1131b9f0,
// 0x1131ba18, 0x1131ba40, 0x1131ba68). The names of the functions are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_MOTORS_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_MOTORS_H

#include "../hk_serializable.h"

// VIEW: part of hkMotorController and its two structures, to be joined with motor_controller.h
// What a motor needs to know about its axis.
struct hkMotorInput {
    hkReal m_position;
    hkReal m_velocity;
    hkReal m_inverseVirtualMass;
    hkReal m_timeStepFactor;
    hkReal m_velocityFactor;
};

// What a motor wants.
struct hkMotorOutput {
    hkReal m_targetVelocity;
    hkReal m_minForce;
    hkReal m_maxForce; // Turned round.
};

class hkMotorController : public hkSerializable {
public:
    struct Cinfo {
        Cinfo(); // 0x56d280
    };

    HK_COUNTED_ALLOCATION(HK_USE_CONSTRAINT)

    virtual const hkClass* getClass() const;
    virtual void calcForces(const hkMotorInput& input, hkMotorOutput& output) = 0;
};

// Keeps an axis at a speed.
class hkVelocityMotor : public hkMotorController {
public:
    static hkClass s_class; // 0x1131b9f0

    struct Cinfo : public hkMotorController::Cinfo {
        Cinfo(); // 0x55be30

        hkReal m_velocityTarget;
        hkReal m_maxForce;
    };

    hkVelocityMotor();
    hkVelocityMotor(const Cinfo& cinfo);
    virtual const hkClass* getClass() const;
    virtual void calcForces(const hkMotorInput& input, hkMotorOutput& output);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    hkReal m_velocityTarget;
    hkReal m_maxForce;
};

// Brings an axis to a position with all its force.
class hkStrongestMotor : public hkMotorController {
public:
    static hkClass s_class; // 0x1131ba18

    struct Cinfo : public hkMotorController::Cinfo {
        Cinfo(); // 0x55bee0

        hkReal m_targetPosition;
        hkReal m_maxForce;
    };

    hkStrongestMotor();
    hkStrongestMotor(const Cinfo& cinfo);
    virtual const hkClass* getClass() const;
    virtual void calcForces(const hkMotorInput& input, hkMotorOutput& output);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    hkReal m_targetPosition;
    hkReal m_maxForce;
};

// Pulls an axis to a position like a damped spring.
class hkSpringDamperMotor : public hkMotorController {
public:
    static hkClass s_class; // 0x1131ba40

    struct Cinfo : public hkMotorController::Cinfo {
        Cinfo(); // 0x55bf90

        hkReal m_targetPosition;
        hkReal m_invSpringConstant;
        hkReal m_maxForce;
        hkReal m_damping;
    };

    hkSpringDamperMotor();
    hkSpringDamperMotor(const Cinfo& cinfo);
    virtual const hkClass* getClass() const;
    virtual void calcForces(const hkMotorInput& input, hkMotorOutput& output);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    hkReal m_targetPosition;
    hkReal m_invSpringConstant;
    hkReal m_maxForce;
    hkReal m_damping;
};

// The same with a limit that does not depend on the spring.
class hkBlendingMotor : public hkMotorController {
public:
    static hkClass s_class; // 0x1131ba68

    struct Cinfo : public hkMotorController::Cinfo {
        Cinfo(); // 0x55c2e0

        hkReal m_targetPosition;
        hkReal m_invSpringConstant;
        hkReal m_maxForce;
        hkReal m_damping;
    };

    hkBlendingMotor();
    hkBlendingMotor(const Cinfo& cinfo);
    virtual const hkClass* getClass() const;
    virtual void calcForces(const hkMotorInput& input, hkMotorOutput& output);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    hkReal m_targetPosition;
    hkReal m_invSpringConstant;
    hkReal m_maxForce;
    hkReal m_damping;
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_MOTORS_H
