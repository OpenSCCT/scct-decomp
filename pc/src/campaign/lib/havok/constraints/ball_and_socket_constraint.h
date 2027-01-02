// ball_and_socket_constraint.h -- holds a point of one body at a point of another
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131b9c8). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_BALL_AND_SOCKET_CONSTRAINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_BALL_AND_SOCKET_CONSTRAINT_H

#include "constraint.h"

class hkBallAndSocketConstraint : public hkRigidConstraint {
public:
    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo(); // 0x55bda0

        // Takes the points as they lie in the bodies.
        void setInBodySpace(hkRigidBody* bodyA, hkRigidBody* bodyB, const hkVector4& pivotA,
            const hkVector4& pivotB);

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
    };

    hkBallAndSocketConstraint(const Cinfo& cinfo); // 0x55bc60
    virtual ~hkBallAndSocketConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    char unk_20[0x40];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_BALL_AND_SOCKET_CONSTRAINT_H
