// versus_live_service_disconnect.cpp -- USXBoxLiveRef::execHandleDisconnectionAtTheEndOfTheMatch
#include "versus_sbase_actor_layout.h"
#include "versus_ubi_globals.h"

// The array and string members of a script class: the class object supplies their values.
template<class T> class TArrayNoInit : public TArray<T> {
};
class FStringNoInit : public FString {
};
#include "versus_sxbox_live_ref.h"

// Set when the server cancelled the match. The name is invented.

struct ULANErrorHandler_eventErrorEventLAN_Parms {
    BYTE EventType;
};

// Engine.LANErrorHandler, the script class that declares the event ErrorEventLAN; only the event is
// declared. The name of the global is invented.
class ULANErrorHandler : public UObject {
public:
    void eventErrorEventLAN(BYTE EventType)
    {
        ULANErrorHandler_eventErrorEventLAN_Parms Parms;
        Parms.EventType = EventType;
        ProcessEvent(FindFunctionChecked(NAME_ErrorEventLAN, 0), &Parms, 0);
    }
};
extern ULANErrorHandler *GTravelNotifyObject;

// USXBoxLiveRef::execHandleDisconnectionAtTheEndOfTheMatch: whether the match was cancelled; shows
// the disconnection error once
void USXBoxLiveRef::execHandleDisconnectionAtTheEndOfTheMatch(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    bool bCancelled = GMatchCancelled;
    *(UBOOL *)Result = bCancelled;
    if (bCancelled) {
        ULANErrorHandler *Notify = GTravelNotifyObject;
        GMatchCancelled = false;
        Notify->eventErrorEventLAN(12);
    }
}
