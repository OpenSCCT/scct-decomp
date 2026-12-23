// versus_ubi_client_tick.cpp -- what the ubi.com client does every frame
//
// Class, method and constant names are ours.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"
#include "versus_gameservice_subsystem.h"

// Milliseconds the library may take.
#define UBI_TICK_TIME 500
#define UBI_TICK_LIMIT 800

INT __stdcall UnkFunc_10b357a0(void *CDKeyClient, INT Milliseconds);

// FRoomPinger::Stop
void FRoomPinger::Stop()
{
    unk_10 = 1;
}

// FUbiClient::Tick
void FUbiClient::Tick()
{
    if (unk_4b4) {
        unk_4b4 = 0;
        Owner->NotifyOnLineEvent(0xad);
    }
    UnkFunc_10b3c900(UBI_TICK_TIME, UBI_TICK_LIMIT);
    UnkFunc_10b3ca70(UBI_TICK_TIME, UBI_TICK_LIMIT);
    if (bEvents[0]) {
        bEvents[0] = 0;
        Owner->NotifyOnLineEvent(0x66);
    }
    if (bEvents[1]) {
        bEvents[1] = 0;
        Owner->NotifyOnLineEvent(0x67);
    }
    if (bEvents[2]) {
        bEvents[2] = 0;
        Owner->NotifyOnLineEvent(0x68);
    }
    if (bEvents[3]) {
        bEvents[3] = 0;
        Owner->NotifyOnLineEvent(0x69);
    }
    if (bEvents[4]) {
        bEvents[4] = 0;
        Owner->NotifyOnLineEvent(0x6c);
    }
    if (CDKeyClient)
        UnkFunc_10b357a0(CDKeyClient, UBI_TICK_TIME);
    if (LoginState == 5) {
        if (Services & 4)
            UnkFunc_10b3c9b0(UBI_TICK_TIME, UBI_TICK_LIMIT);
        if (Services & 8)
            UnkFunc_10b3cc80(UBI_TICK_TIME, UBI_TICK_LIMIT);
        if (Services & 0x10)
            UnkFunc_10b3cdc0(UBI_TICK_TIME, UBI_TICK_LIMIT);
        if (State == 0) {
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
