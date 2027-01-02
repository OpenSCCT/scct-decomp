// prismatic_constraint.h -- lets a body slide along an axis of another
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131bab8). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_PRISMATIC_CONSTRAINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_PRISMATIC_CONSTRAINT_H

#include "constraint.h"

class hkPrismaticConstraint : public hkRigidConstraint {
public:
    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo(); // 0x55dbe0

        // Takes the axis as it lies in the bodies.
        void setInBodySpace(hkRigidBody* bodyA, hkRigidBody* bodyB, const hkVector4& pivotA,
            const hkVector4& pivotB,
            const hkVector4& shaftA, const hkVector4& shaftB, const hkVector4& perpToShaftA,
            const hkVector4& perpToShaftB); // 0xa2bb0

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
        hkVector4 m_shaftInA;
        hkVector4 m_shaftInB;
        hkVector4 m_perpToShaftInB;
        hkRotation m_BtoAoffsetRotation;
        hkReal m_minLimit;
        hkReal m_maxLimit;
        hkReal m_maxFrictionForce;
    };

    hkPrismaticConstraint(const Cinfo& cinfo); // 0x55d5d0
    virtual ~hkPrismaticConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    char unk_20[0xd0];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_PRISMATIC_CONSTRAINT_H
