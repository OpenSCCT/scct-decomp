// hinge_constraint.h -- lets a body turn around an axis of another
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131bbd0). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_HINGE_CONSTRAINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_HINGE_CONSTRAINT_H

#include "constraint.h"

class hkHingeConstraint : public hkRigidConstraint {
public:
    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo(); // 0x562f70

        // Takes the hinge as it lies in the world.
        void setInWorldSpace(hkRigidBody* bodyA, hkRigidBody* bodyB, const hkVector4& pivot,
            const hkVector4& axle);
        // Takes the hinge as it lies in the bodies.
        void setInBodySpace(hkRigidBody* bodyA, hkRigidBody* bodyB, const hkVector4& pivotA,
            const hkVector4& pivotB,
            const hkVector4& axleA, const hkVector4& axleB);

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
        hkVector4 m_axleInB;
        hkVector4 m_perpToAxleInA1;
        hkVector4 m_perpToAxleInA2;
    };

    hkHingeConstraint(const Cinfo& cinfo); // 0x562b00
    virtual ~hkHingeConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    char unk_20[0x80];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_HINGE_CONSTRAINT_H
