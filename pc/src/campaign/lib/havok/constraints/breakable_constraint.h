// breakable_constraint.h -- a constraint that gives way to a strong force
//
// hkBreakableConstraint and the members of its construction record are names in the library's class
// table (0x1131b978). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_BREAKABLE_CONSTRAINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_BREAKABLE_CONSTRAINT_H

#include "constraint.h"

class hkWorld;

class hkBreakableConstraint : public hkRigidConstraint {
public:
    hkBreakableConstraint(hkConstraint* constraint, hkWorld* world); // 0x55b9c0
    virtual ~hkBreakableConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void setBreakingForce(hkReal force) { m_thresholdSqrd = force * force; }

    hkConstraint* m_constraint;
    int unk_24;
    hkReal m_thresholdSqrd;
    char unk_2c[8];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_BREAKABLE_CONSTRAINT_H
