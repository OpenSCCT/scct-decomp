// stiff_spring_constraint.h -- holds two points of two bodies at a distance
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131bae0). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_STIFF_SPRING_CONSTRAINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_STIFF_SPRING_CONSTRAINT_H

#include "constraint.h"

class hkStiffSpringConstraint : public hkRigidConstraint {
public:
    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo(); // 0x55e040

        // Takes the points as they lie in the bodies, and the length from where the bodies are now.
        void setInBodySpace(
            hkRigidBody* bodyA, hkRigidBody* bodyB, const hkVector4& pivotA,
                const hkVector4& pivotB); // 0xa33e0

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
        hkReal m_springLength;
    };

    hkStiffSpringConstraint(const Cinfo& cinfo); // 0x55df10
    virtual ~hkStiffSpringConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    char unk_20[0x30];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_STIFF_SPRING_CONSTRAINT_H
