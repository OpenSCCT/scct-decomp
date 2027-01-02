// wheel_constraint.h -- a wheel that turns, is steered and moves on a spring
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131bb30). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_WHEEL_CONSTRAINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_WHEEL_CONSTRAINT_H

#include "constraint.h"

class hkWheelConstraint : public hkRigidConstraint {
public:
    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo(); // 0x55ff30

        // Takes the axes as they lie in the bodies: A is the wheel, B is the chassis.
        void setInBodySpace(hkRigidBody* bodyA, hkRigidBody* bodyB, const hkVector4& pivotA,
            const hkVector4& pivotB,
            const hkVector4& axleA, const hkVector4& axleB, const hkVector4& suspensionAxisB,
            const hkVector4& steeringAxisB);
        void computePerpendiculars();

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

    hkWheelConstraint(const Cinfo& cinfo); // 0x55f8c0
    virtual ~hkWheelConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    char unk_20[0xc0];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_WHEEL_CONSTRAINT_H
