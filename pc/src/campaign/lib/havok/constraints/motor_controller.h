// motor_controller.h -- what drives the two bodies of a constraint
//
// hkMotorController is a name in the library's class table (0x1131bd10). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_MOTOR_CONTROLLER_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_MOTOR_CONTROLLER_H

#include "../hk_serializable.h"

// What a motor needs to know about its axis.
struct hkMotorInput {
    hkReal m_position;
    hkReal m_velocity;
    hkReal m_inverseVirtualMass;
    hkReal unk_0c;
    hkReal m_velocityFactor;
    hkReal unk_14;
};

// What a motor wants.
struct hkMotorOutput {
    hkReal m_targetVelocity;
    hkReal m_minForce;
    hkReal m_maxForce; // Turned round.
};

class hkMotorController : public hkSerializable {
public:
    virtual const hkClass* getClass() const;
    virtual void calcForces(const hkMotorInput& input, hkMotorOutput& output) = 0;
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_MOTOR_CONTROLLER_H
