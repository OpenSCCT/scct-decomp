// versus_travel_take_request.cpp -- the host recognises a player it let in
#include "versus_travel.h"

// The lookup is inlined into one of the calls below. Its unit is versus-object-find-function.
inline UFunction *UTravelNotify::FindFunctionChecked(FName InName, UBOOL bGlobal)
{
    if (!GScriptFunctionLookupEnabled)
        return 0;
    return CastFunction(FindObjectField(InName, bGlobal));
}

// FTravelListener::TakeRequest: finds the player who comes in with these keys.
void FTravelListener::TakeRequest(INT Key1, INT Key2, TCHAR *OutHost, INT *OutPort)
{
    for (INT i = 0; i < Requests.Num(); i++) {
        if (Requests(i).Key1 == Key1 && Requests(i).Key2 == Key2) {
            appStrncpy(OutHost, Requests(i).Host, 16);
            *OutPort = Requests(i).Port;
            Requests.Remove(i);
            if (Requests.Num() == 0)
                GTravelNotifyObject->eventTravelInfo(TRAVELNOTICE_NoneLeft);
            else
                GTravelNotifyObject->eventTravelInfo(TRAVELNOTICE_Changed);
            return;
        }
    }
    GTravelNotifyObject->eventTravelInfo(TRAVELNOTICE_Changed);
}

// Scaffolding for the link, not part of the unit.
void Driver_travel_take_request(FTravelListener **Listeners, TCHAR *Text)
{
    INT Port;
    Listeners[0]->TakeRequest(1, 2, Text, &Port);
    Listeners[1]->TakeRequest(3, 4, Text + 1, &Port);
}
