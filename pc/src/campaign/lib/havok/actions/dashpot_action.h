// dashpot_action.h -- pulls a point of one body to a point of another
//
// The class name and the members of the construction record are names in the library's class table (0x1131bf4c). The
// other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_ACTIONS_DASHPOT_ACTION_H
#define CAMPAIGN_LIB_HAVOK_ACTIONS_DASHPOT_ACTION_H

#include "../hk_math.h"
#include "binary_action.h"

class hkDashpotAction : public hkBinaryAction {
public:
    struct Cinfo : public hkBinaryAction::Cinfo {
        Cinfo(); // 0x5787b0

        // Takes the points as they lie in the bodies (0x585760).
        void setInBodySpace(hkRigidBody* bodyA, hkRigidBody* bodyB, const hkVector4& pivotA, const hkVector4& pivotB)
        {
            m_bodyA = bodyA;
            m_bodyB = bodyB;
            m_pivotA = pivotA;
            m_pivotB = pivotB;
        }

        hkVector4 m_pivotA;
        hkVector4 m_pivotB;
        hkReal m_strength;
        hkReal m_damping;
    };

    hkDashpotAction(const Cinfo& cinfo); // 0x57ade0
    virtual ~hkDashpotAction() {}
    virtual const hkClass* getClass() const;
    virtual void applyAction(const hkStepInfo& stepInfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    hkVector4 m_pivotA;
    hkVector4 m_pivotB;
    hkReal m_strength;
    hkReal m_damping;
    hkVector4 m_impulse;
};

#endif // CAMPAIGN_LIB_HAVOK_ACTIONS_DASHPOT_ACTION_H
