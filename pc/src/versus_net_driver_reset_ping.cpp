// versus_net_driver_reset_ping.cpp -- UNetDriver: forgetting what it measured
#include "versus_game_engine_layout.h"

#define UNLIMITED_RATE 999999

// UNetDriver::ResetConnectionPing: every connection starts over with an unlimited rate and no
// measured round trips.
void UNetDriver::ResetConnectionPing()
{
    PingResetTime = appSeconds();
    if (ClientConnections.Num()) {
        MaxClientRate = UNLIMITED_RATE;
        for (INT i = 0; i < ClientConnections.Num(); i++) {
            ClientConnections(i)->unk_1d8 = 0;
            ClientConnections(i)->unk_210 = 0;
            ClientConnections(i)->unk_1d4 = 0;
            ClientConnections(i)->RoundTrip = 0.f;
            ClientConnections(i)->UpdateNetSpeed();
        }
    } else if (ServerConnection) {
        ServerConnection->CurrentNetSpeed = UNLIMITED_RATE;
        ServerConnection->unk_1d8 = 0;
        ServerConnection->unk_210 = 0;
        ServerConnection->unk_1d4 = 0;
        ServerConnection->RoundTrip = 0.f;
        ServerConnection->UpdateNetSpeed();
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ResetPing(ULevel *Level)
{
    if (Level && Level->NetDriver)
        Level->NetDriver->ResetConnectionPing();
}
