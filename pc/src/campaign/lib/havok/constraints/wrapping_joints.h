// wrapping_joints.h -- constraints that stand around another constraint and change how it acts
//
// The class names and the members of the construction records are names in the library's class table
// (0x1131b978, 0x1131b9a0). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_WRAPPING_JOINTS_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_WRAPPING_JOINTS_H

#include "constraint.h"
#include "joint_rows.h"

class hkWorld;

// What a listener hears when a constraint gives way.
struct hkConstraintBrokenEvent {
    hkConstraint* m_constraint;
    hkReal m_impulse;
    hkBool m_removed;
};

class hkConstraintBrokenListener {
public:
    virtual void constraintBroken(const hkConstraintBrokenEvent& event) = 0;
};

// VIEW: hkBreakableConstraint with its members, to be joined with breakable_constraint.h
//
// Gives way to a strong force.
class hkBreakableConstraint : public hkConstraint {
public:
    static hkClass s_class; // 0x1131b978

    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo();

        hkBool m_isBroken;
        hkReal m_thresholdSqrd;
        hkBool m_removeWhenBroken;
        hkWorld* m_world;
        hkConstraint* m_constraint;
    };

    hkBreakableConstraint(const Cinfo& cinfo);
    hkBreakableConstraint(hkConstraint* constraint, hkWorld* world);
    virtual ~hkBreakableConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    // What the constructors and updateFromCinfo have in common.
    void setFromCinfo(const Cinfo& cinfo);
    // Tells the solver about the constraint without any rows.
    void buildNoRows(const hkConstraintInput& input, hkConstraintOutput& output);

    int unk_1c;
    hkConstraint* m_constraint;
    hkWorld* m_world;
    hkReal m_thresholdSqrd;
    hkBool m_isBroken;
    hkBool m_removeWhenBroken;
    hkConstraintBrokenListener* m_listener;
};

// Lets another constraint give a little.
class hkMalleableConstraint : public hkConstraint {
public:
    static hkClass s_class; // 0x1131b9a0

    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo();

        hkReal m_tau;
        hkReal m_damping;
        hkConstraint* m_constraint;
    };

    hkMalleableConstraint(const Cinfo& cinfo);
    hkMalleableConstraint(hkConstraint* constraint);
    virtual ~hkMalleableConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    // What the constructors and updateFromCinfo have in common.
    void setFromCinfo(const Cinfo& cinfo);

    int unk_1c;
    hkConstraint* m_constraint;
    hkReal m_tau;
    hkReal m_damping;
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_WRAPPING_JOINTS_H
