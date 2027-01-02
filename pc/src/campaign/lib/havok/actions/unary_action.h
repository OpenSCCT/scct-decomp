// unary_action.h -- an action on one body
//
// The class name and the member of the construction record are names in the library's class table. The other names are
// invented.
#ifndef CAMPAIGN_LIB_HAVOK_ACTIONS_UNARY_ACTION_H
#define CAMPAIGN_LIB_HAVOK_ACTIONS_UNARY_ACTION_H

#include "../rigid_body.h"
#include "action.h"

// VIEW: hkUnaryAction with all its functions, to be joined with motor_action.h
class hkUnaryAction : public hkAction {
public:
    struct Cinfo : public hkAction::Cinfo {
        Cinfo(); // 0x56d2f0

        hkEntity* m_body;
    };

    hkUnaryAction(hkEntity* body);
    hkUnaryAction(const Cinfo& cinfo);
    virtual ~hkUnaryAction();
    virtual const hkClass* getClass() const;
    virtual void entityRemoved(hkEntity* entity);
    virtual void getBodies(hkArray<hkEntity*>& bodies);

    void setBody(hkEntity* body);
    hkWorld* getWorld() const;

    hkEntity* m_body;
};

#endif // CAMPAIGN_LIB_HAVOK_ACTIONS_UNARY_ACTION_H
