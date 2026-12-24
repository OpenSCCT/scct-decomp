// binary_action.h -- actions between two bodies
//
// hkBinaryAction is a name in the library's class table (0x1132b6c8). The names of the functions are invented.
#ifndef CAMPAIGN_LIB_HAVOK_ACTIONS_BINARY_ACTION_H
#define CAMPAIGN_LIB_HAVOK_ACTIONS_BINARY_ACTION_H

#include "action.h"

class hkBinaryAction : public hkAction {
public:
    struct Cinfo : public hkAction::Cinfo {
        Cinfo(); // 0x718c00

        hkRigidBody* m_bodyA;
        hkRigidBody* m_bodyB;
    };

    hkBinaryAction(const Cinfo& cinfo);
    hkBinaryAction(hkRigidBody* bodyA, hkRigidBody* bodyB);
    virtual ~hkBinaryAction();
    virtual const hkClass* getClass() const;
    virtual void getBodies(hkArray<hkEntity*>& bodies);
    virtual void entityRemoved(hkEntity* entity);

    void addToBodies(); // 0x718c30
    void getCinfo(Cinfo& cinfo) const;
    void setBodyA(hkRigidBody* body);
    void setBodyB(hkRigidBody* body);

    hkRigidBody* m_bodyA;
    hkRigidBody* m_bodyB;
};

#endif // CAMPAIGN_LIB_HAVOK_ACTIONS_BINARY_ACTION_H
