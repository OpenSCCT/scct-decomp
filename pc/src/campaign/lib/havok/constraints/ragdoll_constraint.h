// ragdoll_constraint.h -- a joint of a limb: it bends in a cone and twists
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131bb58). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_RAGDOLL_CONSTRAINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_RAGDOLL_CONSTRAINT_H

#include "constraint.h"

class hkRagdollConstraint : public hkRigidConstraint {
public:
    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo(); // 0x560fb0

        // Takes the axes as they lie in the bodies.
        void setInBodySpace(hkRigidBody* bodyA, hkRigidBody* bodyB, const hkVector4& pivotA,
            const hkVector4& pivotB,
            const hkVector4& planeAxisA, const hkVector4& planeAxisB, const hkVector4& twistAxisA,
            const hkVector4& twistAxisB); // 0xcb340

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
        hkVector4 m_planeAxisInA;
        hkVector4 m_planeAxisInB;
        hkVector4 m_twistAxisInA;
        hkVector4 m_twistAxisInB;
        hkReal m_coneMinAngle;
        hkReal m_planeMinAngle;
        hkReal m_planeMaxAngle;
        hkReal m_twistMinAngle;
        hkReal m_twistMaxAngle;
        hkReal m_maxFrictionTorque;
    };

    hkRagdollConstraint(const Cinfo& cinfo); // 0x560570
    virtual ~hkRagdollConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    char unk_20[0xc0];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_RAGDOLL_CONSTRAINT_H
