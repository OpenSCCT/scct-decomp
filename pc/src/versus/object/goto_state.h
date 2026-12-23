// goto_state.h -- EGotoState, what UObject::GotoState returns
#ifndef VERSUS_OBJECT_GOTO_STATE_H
#define VERSUS_OBJECT_GOTO_STATE_H

enum EGotoState {
    GOTOSTATE_NotFound,
    GOTOSTATE_Success,
    GOTOSTATE_Preempted,
};

#endif
