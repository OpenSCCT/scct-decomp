// versus_ubi_client_events.h -- what the ubi.com client's callbacks share
//
// Names are ours, except the script event and the class member that calls it, which follow
// versus_gameservice_events.cpp.
#ifndef VERSUS_UBI_CLIENT_EVENTS_H
#define VERSUS_UBI_CLIENT_EVENTS_H

#include "versus_build.h"
#include "versus_ubi_client.h"

#define UBI_RESULT_Ok 0x26                 // the first argument of an answer
#define UBI_ROOM_PASSWORD_FLAGS 0x80

enum { NAME_ErrorEventLAN = 5137 };        // index of the engine's hard-coded name

class UFunction;
class FName {
public:
    FName(INT InIndex) : Index(InIndex) {}
    INT Index;
};
class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);

    UFunction *FindFunctionChecked(FName Name, INT Global);
};
// Engine's object that shows travel errors; its class is not known beyond this event.
struct UTravelNotify_eventErrorEventLAN_Parms {
    BYTE EventType;
};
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

extern const FLOAT GTimeNever;             // 1e30 seconds

#endif
