// prismatic_joint.h -- lets a body slide along an axis of another
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131bab8). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_PRISMATIC_JOINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_PRISMATIC_JOINT_H

#include "constraint.h"
#include "joint_rows.h"

// VIEW: hkPrismaticConstraint with its members, to be joined with prismatic_constraint.h
class hkPrismaticConstraint : public hkRigidConstraint {
public:
    static hkClass s_class; // 0x1131bab8

    enum { NUM_RESULTS = 7 };

    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo();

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

    hkPrismaticConstraint(const Cinfo& cinfo);
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults() { return m_results; }
    virtual int getNumResults() const { return NUM_RESULTS; }
    // Whether the members make sense.
    virtual hkBool needsCallback() const;
    virtual int getType() const { return 6; }
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    // What the constructor and updateFromCinfo have in common.
    void setFromCinfo(const Cinfo& cinfo);

    hkVector4 m_pivotInA;
    hkVector4 m_pivotInB;
    hkVector4 m_shaftInA;
    hkVector4 m_shaftInB;
    hkVector4 m_perpToShaftInB;
    hkRotation m_BtoAoffsetRotation;
    hkReal m_minLimit;
    hkReal m_maxLimit;
    hkReal m_maxFrictionForce;
    hkConstraintResult m_results[NUM_RESULTS];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_PRISMATIC_JOINT_H
