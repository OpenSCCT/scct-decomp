// angular_dashpot_action.h -- turns one body to the direction of another
//
// The class name and the members of the construction record are names in the library's class table (0x1131bf74). The
// other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_ACTIONS_ANGULAR_DASHPOT_ACTION_H
#define CAMPAIGN_LIB_HAVOK_ACTIONS_ANGULAR_DASHPOT_ACTION_H

#include "../hk_math.h"
#include "binary_action.h"

class hkAngularDashpotAction : public hkBinaryAction {
public:
    struct Cinfo : public hkBinaryAction::Cinfo {
        Cinfo(); // 0x5788a0

        // Takes the rotation as body B sees body A. Invented name.
        __forceinline void setInBodySpace(hkRigidBody* bodyA, hkRigidBody* bodyB, const hkRotation& rotation)
        {
            m_bodyA = bodyA;
            m_bodyB = bodyB;
            hkQuaternion quaternion;
            quaternion.setFromRotation(rotation);
            m_rotation = quaternion;
        }

        hkQuaternion m_rotation;
        hkReal m_strength;
        hkReal m_damping;
    };

    hkAngularDashpotAction(const Cinfo& cinfo);
    virtual ~hkAngularDashpotAction() {}
    virtual const hkClass* getClass() const;
    virtual void applyAction(const hkStepInfo& stepInfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    hkQuaternion m_rotation;
    hkReal m_strength;
    hkReal m_damping;
};

#endif // CAMPAIGN_LIB_HAVOK_ACTIONS_ANGULAR_DASHPOT_ACTION_H
