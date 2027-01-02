// limited_hinge_joint.h -- a hinge that turns only so far, and one with a motor
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131bba8, 0x1131ba90). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_LIMITED_HINGE_JOINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_LIMITED_HINGE_JOINT_H

#include "constraint.h"
#include "joint_rows.h"
#include "motors.h"

// VIEW: hkLimitedHingeConstraint with its members, to be joined with limited_hinge_constraint.h
class hkLimitedHingeConstraint : public hkRigidConstraint {
public:
    static hkClass s_class; // 0x1131bba8

    enum { NUM_RESULTS = 7 };

    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo();

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
        hkVector4 m_axleInA;
        hkVector4 m_axleInB;
        hkVector4 m_perpToAxleInA1;
        hkVector4 m_perpToAxleInA2;
        hkVector4 m_perpToFreeAxisInB;
        hkReal m_minAngle;
        hkReal m_maxAngle;
        hkReal m_maxFrictionTorque;
    };

    hkLimitedHingeConstraint(const Cinfo& cinfo);
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults() { return m_results; }
    virtual int getNumResults() const { return NUM_RESULTS; }
    // Whether the members make sense.
    virtual hkBool needsCallback() const;
    virtual int getType() const { return 2; }
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    // What the constructor and updateFromCinfo have in common.
    void setFromCinfo(const Cinfo& cinfo);

    hkVector4 m_pivotInA;
    hkVector4 m_axleInA;
    hkVector4 m_perpToAxleInA1;
    hkVector4 m_perpToAxleInA2;
    hkVector4 m_pivotInB;
    hkVector4 m_axleInB;
    hkVector4 m_perpToFreeAxisInB;
    hkConstraintResult m_results[NUM_RESULTS];
    hkReal m_minAngle;
    hkReal m_maxAngle;
    hkReal m_maxFrictionTorque;
    hkReal m_previousAngle;
};

// A hinge that a motor turns.
class hkPoweredHingeConstraint : public hkLimitedHingeConstraint {
public:
    static hkClass s_class; // 0x1131ba90

    struct Cinfo : public hkLimitedHingeConstraint::Cinfo {
        Cinfo();

        hkMotorController* m_motor;
        hkBool m_ignoreLimits;
        hkBool m_motorActive;
    };

    hkPoweredHingeConstraint(const Cinfo& cinfo);
    virtual ~hkPoweredHingeConstraint();
    virtual const hkClass* getClass() const;
    virtual int getType() const { return 4; }
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void setFromCinfo(const Cinfo& cinfo);
    hkBool isMotorActive() const { return m_motorActive; }

    hkBool m_motorActive;
    hkReal m_numTurns;
    hkMotorController* m_motor;
    hkBool m_ignoreLimits;
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_LIMITED_HINGE_JOINT_H
