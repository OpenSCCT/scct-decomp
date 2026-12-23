// ubi_client_enter_room.cpp -- the ubi.com client travels to the host of a room
//
// The method's name is ours. The launcher's class and member names follow
// service/gameservice_travel.h.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "travel_globals.h"
#include "gameservice_subsystem.h"
#include "travel_classes.h"

class UPlayer;
class UEngine;

#include "../engine/running_engine.h"

// FUbiClient::EnterRoom
void FUbiClient::EnterRoom()
{
    FString AuthText = Owner->FormatBytes(&AuthId, sizeof(AuthId));
    FString URL = FString::Printf(L"%s:%d%s?AUTHID=%s", appFromAnsi(JoinAddress.Text, 0),
                                  JoinAddress.Port, *Owner->TravelOptions, AuthText);
    GTravelLauncher = new FTravelLauncher(Owner->Player, FString(*URL), 0, TRAVEL_Absolute,
                                          (UEngine *)unk_3923c0, Owner);
    Owner->NotifyMatchEvent(EVTLIVE_MATCH_JOINING);
}

// Scaffolding for the link, not part of the unit.
void Driver_EnterRoom(FUbiClient *Client)
{
    Client[0].EnterRoom();
    Client[1].EnterRoom();
}
