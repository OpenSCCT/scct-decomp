// motor_action.h -- turns a body around an axis
//
// The class name and the members of the construction record are names in the library's class table (0x1131be40). The
// other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_ACTIONS_MOTOR_ACTION_H
#define CAMPAIGN_LIB_HAVOK_ACTIONS_MOTOR_ACTION_H

#include "../hk_math.h"
#include "action.h"

// An action on one body.
class hkUnaryAction : public hkAction {
public:
    struct Cinfo : public hkAction::Cinfo {
        Cinfo(); // 0x56d2f0

        hkRigidBody* m_body;
    };

    hkUnaryAction(hkRigidBody* body);
    hkUnaryAction(const Cinfo& cinfo); // 0x55e1a0
    virtual ~hkUnaryAction();
    virtual const hkClass* getClass() const;
    virtual void entityRemoved(hkEntity* entity);
    virtual void getBodies(hkArray<hkEntity*>& bodies);

    void getCinfo(Cinfo& cinfo) const; // 0x55e0e0

    hkRigidBody* m_body;
    int unk_1c;
};

class hkMotorAction : public hkUnaryAction {
public:
    struct Cinfo : public hkUnaryAction::Cinfo {
        Cinfo()
        {
            m_axis.setZero();
            m_spinRate = 0.0f;
            m_gain = 2.0f;
            m_active = true;
        }

        hkVector4 m_axis;
        hkReal m_spinRate;
        hkReal m_gain;
        hkBool m_active;
    };

    hkMotorAction(hkRigidBody* body, const hkVector4& axis, hkReal spinRate, hkReal gain); // 0xa3c40
    hkMotorAction(const Cinfo& cinfo);
    virtual const hkClass* getClass() const;
    virtual void applyAction(const hkStepInfo& stepInfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    hkVector4 m_axis;
    hkReal m_spinRate;
    hkReal m_gain;
    hkBool m_active;
};

#endif // CAMPAIGN_LIB_HAVOK_ACTIONS_MOTOR_ACTION_H
