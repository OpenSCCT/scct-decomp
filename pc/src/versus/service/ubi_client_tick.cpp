// ubi_client_tick.cpp -- what the ubi.com client does every frame
//
// Class, method and constant names are ours.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"
#include "gameservice_subsystem.h"

// Milliseconds the library may take.
#define UBI_TICK_TIME 500
#define UBI_TICK_LIMIT 800

INT __stdcall UnkFunc_10b357a0(void *CDKeyClient, INT Milliseconds);

// FRoomPinger::Stop
void FRoomPinger::Stop()
{
    bStopped = 1;
}

// FUbiClient::Tick
void FUbiClient::Tick()
{
    if (bMessageOfTheDayReceived) {
        bMessageOfTheDayReceived = 0;
        Owner->NotifyOnLineEvent(EVTGS_MOTD_RECVD);
    }
    UnkFunc_10b3c900(UBI_TICK_TIME, UBI_TICK_LIMIT);
    UnkFunc_10b3ca70(UBI_TICK_TIME, UBI_TICK_LIMIT);
    if (bListChanged[UBILIST_Lobbies]) {
        bListChanged[UBILIST_Lobbies] = 0;
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_LOBBYLISTUPDATED);
    }
    if (bListChanged[UBILIST_Rooms]) {
        bListChanged[UBILIST_Rooms] = 0;
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_ROOMLISTUPDATED);
    }
    if (bListChanged[UBILIST_Players]) {
        bListChanged[UBILIST_Players] = 0;
        Owner->NotifyOnLineEvent(EVTGS_PLAYERS_LISTUPDATED);
    }
    if (bListChanged[UBILIST_Friends]) {
        bListChanged[UBILIST_Friends] = 0;
        Owner->NotifyOnLineEvent(EVTGS_FRIENDS_LISTUPDATED);
    }
    if (bListChanged[UBILIST_BlackList]) {
        bListChanged[UBILIST_BlackList] = 0;
        Owner->NotifyOnLineEvent(EVTGS_BLACKLIST_LISTUPDATED);
    }
    if (CDKeyClient)
        UnkFunc_10b357a0(CDKeyClient, UBI_TICK_TIME);
    if (LoginState == LOGIN_LoggedOn) {
        if (Services & 4)
            UnkFunc_10b3c9b0(UBI_TICK_TIME, UBI_TICK_LIMIT);
        if (Services & 8)
            UnkFunc_10b3cc80(UBI_TICK_TIME, UBI_TICK_LIMIT);
        if (Services & 0x10)
            UnkFunc_10b3cdc0(UBI_TICK_TIME, UBI_TICK_LIMIT);
        if (State == UBISTATE_None) {
            if (PingerState != 0)
                Pinger.Restart();
            Pinger.Tick();
            TickStandings();
        } else if (PingerState == 0) {
            Pinger.Stop();
        }
        PingerState = State;
        TickRequests();
        if (Owner->IsResultsTimeOver())
            Owner->SendResults(1);
    }
    TickAddressQueries();
}

// Scaffolding for the link, not part of the unit.
void Driver_Tick(FUbiClient *Client)
{
    Client[0].Tick();
    Client[1].Tick();
}
