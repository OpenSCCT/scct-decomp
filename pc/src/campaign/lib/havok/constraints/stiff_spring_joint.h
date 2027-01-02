// stiff_spring_joint.h -- holds two points of two bodies at a distance
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131bae0). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_STIFF_SPRING_JOINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_STIFF_SPRING_JOINT_H

#include "constraint.h"
#include "joint_rows.h"

// VIEW: hkStiffSpringConstraint with its members, to be joined with stiff_spring_constraint.h
class hkStiffSpringConstraint : public hkRigidConstraint {
public:
    static hkClass s_class; // 0x1131bae0

    enum { NUM_RESULTS = 1 };

    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo();

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
        hkReal m_springLength;
    };

    hkStiffSpringConstraint(const Cinfo& cinfo);
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults() { return m_results; }
    virtual int getNumResults() const { return NUM_RESULTS; }
    // Whether the members make sense.
    virtual hkBool needsCallback() const;
    virtual int getType() const { return 8; }
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    // What the constructor and updateFromCinfo have in common.
    void setFromCinfo(const Cinfo& cinfo);

    hkVector4 m_pivotInA;
    hkVector4 m_pivotInB;
    hkReal m_springLength;
    hkConstraintResult m_results[NUM_RESULTS];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_STIFF_SPRING_JOINT_H
