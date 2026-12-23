// versus_travel_listener_tick.cpp -- the host drops the players it let in who never came
#include "versus_travel.h"
#include "versus_travel_game.h"

// FTravelListener::Tick
void FTravelListener::Tick()
{
    for (INT i = Requests.Num() - 1; i >= 0; i--) {
        if (_lan_mode == LAN_MODE_CDKEYS && Requests(i).Status != AUTH_Accepted) {
            INT Status = ((UGameServiceSubsystem *)unk_3923c0->Matchmaking)
                             ->CheckCDKey(FString(Requests(i).AuthID));
            if (Status != Requests(i).Status) {
                Requests(i).Status = Status;
                if (Status == AUTH_Accepted) {
                    Requests(i).AuthID[0] = 0;
                    Accept(i, 0);
                    continue;
                } else if (Status == AUTH_Retry) {
                    Requests(i).ExpireTime = appSeconds() + 5.0;
                } else {
                    Requests.Remove(i);
                    GTravelNotifyObject->eventTravelError(TRAVELNOTICE_RequestExpired);
                    // FAKEMATCH: a plain eventTravelInfo(TRAVELNOTICE_NoneLeft), as below. Retail left
                    // this one call out of line; the local keeps the link from inlining it.
                    BYTE Notice = TRAVELNOTICE_NoneLeft;
                    if (Requests.Num() == 0)
                        GTravelNotifyObject->eventTravelInfo(Notice);
                    continue;
                }
            }
        }
        if (Requests(i).ExpireTime < appSeconds()) {
            Requests.Remove(i);
            GTravelNotifyObject->eventTravelError(TRAVELNOTICE_RequestExpired);
            if (Requests.Num() == 0)
                GTravelNotifyObject->eventTravelInfo(TRAVELNOTICE_NoneLeft);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_travel_listener_tick(FTravelListener **Listeners)
{
    Listeners[0]->Tick();
    Listeners[1]->Tick();
}
