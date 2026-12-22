// versus_live_service_disconnect.cpp -- USXBoxLiveRef::execHandleDisconnectionAtTheEndOfTheMatch
#include "versus_sbase_actor_layout.h"

// SBase.SXBoxLiveRef; only the native below is declared.
class USXBoxLiveRef : public UObject {
public:
    DECLARE_NATIVE(execHandleDisconnectionAtTheEndOfTheMatch)
};

// Set when the server cancelled the match.
extern bool GMatchCancelled;

struct UTravelNotify_eventErrorEventLAN_Parms {
    BYTE EventType;
};

// The engine object that shows travel errors; its class is not known beyond this event.
class UTravelNotify : public UObject {
public:
    void eventErrorEventLAN(BYTE EventType)
    {
        UTravelNotify_eventErrorEventLAN_Parms Parms;
        Parms.EventType = EventType;
        ProcessEvent(FindFunctionChecked(NAME_ErrorEventLAN, 0), &Parms, 0);
    }
};
extern UTravelNotify *GTravelNotifyObject;

// USXBoxLiveRef::execHandleDisconnectionAtTheEndOfTheMatch: whether the match was cancelled; shows
// the disconnection error once
void USXBoxLiveRef::execHandleDisconnectionAtTheEndOfTheMatch(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    bool bCancelled = GMatchCancelled;
    *(UBOOL *)Result = bCancelled;
    if (bCancelled) {
        UTravelNotify *Notify = GTravelNotifyObject;
        GMatchCancelled = false;
        Notify->eventErrorEventLAN(12);
    }
}
