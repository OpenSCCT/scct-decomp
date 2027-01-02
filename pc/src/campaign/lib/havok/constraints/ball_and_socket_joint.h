// ball_and_socket_joint.h -- holds a point of one body at a point of another
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131b9c8). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_BALL_AND_SOCKET_JOINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_BALL_AND_SOCKET_JOINT_H

#include "constraint.h"
#include "joint_rows.h"

// VIEW: hkBallAndSocketConstraint with its members, to be joined with ball_and_socket_constraint.h
class hkBallAndSocketConstraint : public hkRigidConstraint {
public:
    static hkClass s_class; // 0x1131b9c8

    enum { NUM_RESULTS = 3 };

    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo();

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
    };

    hkBallAndSocketConstraint(const Cinfo& cinfo);
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults() { return m_results; }
    virtual int getNumResults() const { return NUM_RESULTS; }
    virtual hkBool needsCallback() const { return true; }
    virtual int getType() const { return 1; }
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    // What the constructor and updateFromCinfo have in common.
    void setFromCinfo(const Cinfo& cinfo);

    hkVector4 m_pivotInA;
    hkVector4 m_pivotInB;
    hkConstraintResult m_results[NUM_RESULTS];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_BALL_AND_SOCKET_JOINT_H
