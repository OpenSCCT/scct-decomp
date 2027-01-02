// wheel_joint.h -- a wheel that turns, is steered and moves on a spring
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131bb30). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_WHEEL_JOINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_WHEEL_JOINT_H

#include "constraint.h"
#include "joint_rows.h"

// VIEW: hkWheelConstraint with its members, to be joined with wheel_constraint.h
class hkWheelConstraint : public hkRigidConstraint {
public:
    static hkClass s_class; // 0x1131bb30

    enum { NUM_RESULTS = 6 };

    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo();

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
        hkVector4 m_steeringAxisInB;
        hkVector4 m_perpToSteeringAxisInB;
        hkVector4 m_axleInA;
        hkVector4 m_referenceAxleInB;
        hkVector4 m_suspensionAxisInB;
        hkVector4 m_perpToSuspensionAxisInB;
        hkReal m_suspensionMinLimit;
        hkReal m_suspensionMaxLimit;
        hkReal m_suspensionStrength;
        hkReal m_suspensionDamping;
    };

    hkWheelConstraint(const Cinfo& cinfo);
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults() { return m_results; }
    virtual int getNumResults() const { return NUM_RESULTS; }
    // Whether the members make sense.
    virtual hkBool needsCallback() const;
    virtual int getType() const { return 9; }
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    // What the constructor and updateFromCinfo have in common.
    void setFromCinfo(const Cinfo& cinfo);
    // Turns the wheel about the steering axis.
    void setSteeringAngle(hkReal angle);

    hkReal m_suspensionMinLimit;
    hkReal m_suspensionMaxLimit;
    hkReal m_suspensionStrength;
    hkReal m_suspensionDamping;
    hkVector4 m_pivotInA;
    hkVector4 m_pivotInB;
    hkVector4 m_steeringAxisInB;
    hkVector4 m_perpToSteeringAxisInB;
    hkVector4 m_axleInA;
    hkVector4 m_referenceAxleInB;
    hkVector4 m_suspensionAxisInB;
    hkVector4 m_perpToSuspensionAxisInB;
    hkConstraintResult m_results[NUM_RESULTS];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_WHEEL_JOINT_H
