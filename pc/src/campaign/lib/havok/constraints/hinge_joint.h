// hinge_joint.h -- lets a body turn around an axis of another
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131bbd0). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_HINGE_JOINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_HINGE_JOINT_H

#include "constraint.h"
#include "joint_rows.h"

// VIEW: hkHingeConstraint with its members, to be joined with hinge_constraint.h
class hkHingeConstraint : public hkRigidConstraint {
public:
    static hkClass s_class; // 0x1131bbd0

    enum { NUM_RESULTS = 5 };

    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo();

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
        hkVector4 m_axleInB;
        hkVector4 m_perpToAxleInA1;
        hkVector4 m_perpToAxleInA2;
    };

    hkHingeConstraint(const Cinfo& cinfo);
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults() { return m_results; }
    virtual int getNumResults() const { return NUM_RESULTS; }
    // Whether the members make sense.
    virtual hkBool needsCallback() const;
    virtual int getType() const { return 1; }
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    // What the constructor and updateFromCinfo have in common.
    void setFromCinfo(const Cinfo& cinfo);

    hkVector4 m_pivotInA;
    hkVector4 m_perpToAxleInA1;
    hkVector4 m_perpToAxleInA2;
    hkVector4 m_pivotInB;
    hkVector4 m_axleInB;
    hkConstraintResult m_results[NUM_RESULTS];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_HINGE_JOINT_H
