// ubi_client_events.h -- what the ubi.com client's callbacks share
//
// Names are ours, except the script event and the class member that calls it, which follow
// service/game_service.cpp.
#ifndef VERSUS_SERVICE_UBI_CLIENT_EVENTS_H
#define VERSUS_SERVICE_UBI_CLIENT_EVENTS_H

#include "../build.h"
#include "ubi_client.h"
#include "gameservice_subsystem.h"
#include "travel_globals.h"
#include "../core/name.h"

#define UBI_RESULT_Ok 0x26                 // the first argument of an answer
#define UBI_ROOM_PASSWORD_FLAGS 0x80

// Engine's object that shows travel errors; its class is not known beyond this event.
struct ULANErrorHandler_eventErrorEventLAN_Parms {
    BYTE EventType;
};
class ULANErrorHandler : public UObject {
public:
    void eventErrorEventLAN(BYTE EventType)
    {
        ULANErrorHandler_eventErrorEventLAN_Parms Parms;
        Parms.EventType = EventType;
        ProcessEvent(FindFunctionChecked(NAME_ErrorEventLAN, 0), &Parms, 0);
    }
};

extern const FLOAT GTimeNever;             // 1e30 seconds

#endif
