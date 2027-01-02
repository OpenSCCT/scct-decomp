// constraint.h -- a joint between two bodies
//
// hkConstraint and hkRigidConstraint and the members of their construction records are names in the
// library's class table (0x1131bc98, 0x1131bce8). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_CONSTRAINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_CONSTRAINT_H

#include "../actions/action.h"
#include "../hk_math.h"

class hkConstraintOwner;
struct hkConstraintInput;
struct hkConstraintOutput;
struct hkConstraintResult;

// How much room the solver needs for a constraint. The class table gives the names of the members.
struct hkConstraintInfo {
    void clear()
    {
        // The members as a row of numbers: retail has the loop, written out.
        for (int i = 0; i < 4; ++i) {
            (&m_maxSizeOfJacobians)[i] = 0;
        }
    }
    // More rows.
    void add(int sizeOfSchemas, int sizeOfJacobians, int numSolverResults)
    {
        m_sizeOfSchemas += sizeOfSchemas;
        m_sizeOfJacobians += sizeOfJacobians;
        m_numSolverResults += numSolverResults;
    }

    int m_maxSizeOfJacobians;
    int m_sizeOfJacobians;
    int m_sizeOfSchemas;
    int m_numSolverResults;
};

class hkConstraint : public hkSerializable, public hkEntityListener {
public:
    static hkClass s_class; // 0x1131bc98

    struct Cinfo {
        Cinfo(); // 0x56d260

        hkEntity* m_bodyA;
        hkEntity* m_bodyB;
        unsigned int m_userData;
    };

    HK_COUNTED_ALLOCATION(HK_USE_CONSTRAINT)

    hkConstraint()
    {
        m_owner = 0;
        m_bodyB = 0;
        m_bodyA = 0;
        m_userData = 0;
    }
    hkConstraint(const Cinfo& cinfo); // 0x56d1a0
    virtual ~hkConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults() = 0;
    virtual int getNumResults() const = 0;
    virtual hkBool needsCallback() const = 0;
    virtual int getType() const = 0;
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output) = 0;
    virtual void getInfo(hkConstraintInfo& info) const = 0;

    void getCinfo(Cinfo& cinfo) const;        // 0x56d010
    void updateFromCinfo(const Cinfo& cinfo); // 0x56d000
    hkEntity* getBodyA() const { return m_bodyA; }
    hkEntity* getBodyB() const { return m_bodyB; }
    void setBodyA(hkEntity* body); // 0x56d100
    void setBodyB(hkEntity* body); // 0x56d150

    hkEntity* m_bodyA;
    hkEntity* m_bodyB;
    hkConstraintOwner* m_owner;
    unsigned int m_userData;
};

// What every constraint of the library derives from.
class hkRigidConstraint : public hkConstraint {
public:
    hkRigidConstraint(hkEntity* bodyA, hkEntity* bodyB) // 0x71b0a0
    {
        setBodyA(bodyA);
        setBodyB(bodyB);
    }
    hkRigidConstraint(const Cinfo& cinfo) : hkConstraint(cinfo) {}
    virtual const hkClass* getClass() const;

    int unk_1c;
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_CONSTRAINT_H
