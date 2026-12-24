// driver_input_component.h -- hkDriverInputComponent, what the driver asks for, and
// hkDefaultAnalogDriverInput, which
// takes it from an analog stick
#ifndef CAMPAIGN_LIB_HAVOK_DRIVER_INPUT_COMPONENT_H
#define CAMPAIGN_LIB_HAVOK_DRIVER_INPUT_COMPONENT_H

#include "vehicle_component.h"

// The table is at 0x111514ec, the class description at 0x1131c2fc. The names of the members are
// invented.
class hkDriverInputComponent : public hkVehicleComponent {
public:
    struct Cinfo : public hkVehicleComponent::Cinfo {
        Cinfo();
    };

    hkDriverInputComponent(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    hkReal m_acceleratorInput;
    hkReal m_brakeInput;
    hkReal m_steeringInput;
    bool m_handbrakeInput;
    hkBool m_reverseInput;
};

// The table is at 0x11151520, the class description at 0x1131c11c. The members that Cinfo has too
// carry the names of the description, the other names are invented.
class hkDefaultAnalogDriverInput : public hkDriverInputComponent {
public:
    struct Cinfo : public hkDriverInputComponent::Cinfo {
        Cinfo();

        hkReal m_slopeChangePointX;
        hkReal m_initialSlope;
        hkReal m_deadZone;
        bool m_autoReverse;
    };

    hkDefaultAnalogDriverInput(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;
    virtual void update(const hkVehicleStepInfo& stepInfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);

    hkReal getSteering() const;
    hkReal getAcceleration() const;
    hkReal getBraking() const;
    hkBool getReverse() const;

    hkReal m_stickX;
    hkReal m_stickY;
    bool m_handbrakePressed;
    bool m_reversePressed;
    hkReal m_slopeChangePointX;
    hkReal m_initialSlope;
    hkReal m_finalSlope;
    hkReal m_slopeChangePointY;
    hkReal m_deadZone;
    bool m_autoReverse;

private:
    hkReal getForwardStick() const;
    void setMembers(const Cinfo& cinfo);
};

#endif // CAMPAIGN_LIB_HAVOK_DRIVER_INPUT_COMPONENT_H
