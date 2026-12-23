// versus_ubi_client_enter_room.cpp -- the ubi.com client travels to the host of a room
//
// The method's name is ours. The launcher's class and member names follow
// versus_gameservice_travel.h.
#include "versus_ubi_arrays.h"
#include "versus_ubi_client_events.h"
#include "versus_travel_globals.h"
#include "versus_gameservice_subsystem.h"

enum ETravelType { TRAVEL_Absolute, TRAVEL_Partial, TRAVEL_Relative };

class UPlayer;
class UEngine;

// Contacts a host before the player travels there.
class FTravelLauncher {
public:
    FTravelLauncher(UPlayer *InPlayer, FString InURL, UBOOL bInItems, ETravelType InTravelType,
                    UEngine *InEngine, UBOOL bExtra);
    void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }

    DWORD unk_0[0x48 / sizeof(DWORD)];
};

#include "versus_running_engine.h"

// FUbiClient::EnterRoom
void FUbiClient::EnterRoom()
{
    FString AuthText = Owner->FormatBytes(&AuthId, sizeof(AuthId));
    FString URL = FString::Printf(L"%s:%d%s?AUTHID=%s", appFromAnsi(JoinAddress.Text, 0),
                                  JoinAddress.Port, *Owner->TravelOptions, AuthText);
    GTravelLauncher = new FTravelLauncher(Owner->Player, FString(*URL), 0, TRAVEL_Absolute,
                                          (UEngine *)unk_3923c0, (UBOOL)Owner);
    Owner->NotifyMatchEvent(0x17);
}

// Scaffolding for the link, not part of the unit.
void Driver_EnterRoom(FUbiClient *Client)
{
    Client[0].EnterRoom();
    Client[1].EnterRoom();
}
