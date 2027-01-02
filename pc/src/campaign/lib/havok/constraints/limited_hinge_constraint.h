// limited_hinge_constraint.h -- a hinge that turns only so far
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131bba8). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_LIMITED_HINGE_CONSTRAINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_LIMITED_HINGE_CONSTRAINT_H

#include "constraint.h"

class hkLimitedHingeConstraint : public hkRigidConstraint {
public:
    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo(); // 0x5627c0

        // Takes the hinge as it lies in the world.
        void setInWorldSpace(hkRigidBody* bodyA, hkRigidBody* bodyB, const hkVector4& pivot,
            const hkVector4& axle);
        // Takes the hinge as it lies in the bodies.
        void setInBodySpace(hkRigidBody* bodyA, hkRigidBody* bodyB, const hkVector4& pivotA,
            const hkVector4& pivotB,
            const hkVector4& axleA, const hkVector4& axleB, const hkVector4& perpToAxleA,
            const hkVector4& perpToAxleB); // 0xa2000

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

    hkLimitedHingeConstraint(const Cinfo& cinfo); // 0x561f30
    virtual ~hkLimitedHingeConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    char unk_20[0xa8];
    hkReal m_minAngle;
    hkReal m_maxAngle;
    char unk_d0[0x10];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_LIMITED_HINGE_CONSTRAINT_H
