// versus_net_connection_update_speed.cpp -- UNetConnection: the send rate follows the round trips
#include "versus_game_engine_layout.h"

extern INT _lan_mode;

#define PING_SETTLE_SECONDS 2.0

// Adapts the send rate to the measured round trips. A client adapts its own connection, a server
// one rate for all of its clients, by the slowest of them. Just after a reset the rate is the
// highest one.
void UNetConnection::UpdateNetSpeed()
{
    if (this == Driver->ServerConnection) {
        INT MinRate, MaxRate;
        if (_lan_mode == 1) {
            MinRate = Driver->ClientLimits.LanMinRate;
            MaxRate = Driver->ClientLimits.LanMaxRate;
        } else {
            MinRate = Driver->ClientLimits.MinRate;
            MaxRate = Driver->ClientLimits.MaxRate;
        }
        if (CurrentNetSpeed > MaxRate)
            CurrentNetSpeed = MaxRate;
        else if (CurrentNetSpeed < MinRate)
            CurrentNetSpeed = MinRate;

        if (RoundTrip > Driver->ClientLimits.BadTrip)
            CurrentNetSpeed = MinRate;
        else if (RoundTrip > Driver->ClientLimits.GoodTrip) {
            if (CurrentNetSpeed > MinRate)
                CurrentNetSpeed = (RoundTrip - Driver->ClientLimits.GoodTrip) * (MinRate - MaxRate)
                    / (Driver->ClientLimits.BadTrip - Driver->ClientLimits.GoodTrip) + MaxRate;
        } else if (CurrentNetSpeed < MaxRate)
            CurrentNetSpeed += Driver->ClientLimits.Step;

        if (appSeconds() - Driver->PingResetTime < PING_SETTLE_SECONDS)
            CurrentNetSpeed = MaxRate;
    } else {
        INT Step, MinRate, MaxRate;
        FLOAT GoodTrip, BadTrip;
        if (Actor && Actor->Level) {
            if (Actor->Level->NetMode == NM_DedicatedServer) {
                Step = Driver->DedicatedLimits.Step;
                GoodTrip = Driver->DedicatedLimits.GoodTrip;
                BadTrip = Driver->DedicatedLimits.BadTrip;
                if (_lan_mode == 1) {
                    MinRate = Driver->DedicatedLimits.LanMinRate;
                    MaxRate = Driver->DedicatedLimits.LanMaxRate;
                } else {
                    MinRate = Driver->DedicatedLimits.MinRate;
                    MaxRate = Driver->DedicatedLimits.MaxRate;
                }
            } else {
                Step = Driver->ListenLimits.Step;
                GoodTrip = Driver->ListenLimits.GoodTrip;
                BadTrip = Driver->ListenLimits.BadTrip;
                if (_lan_mode == 1) {
                    MinRate = Driver->ListenLimits.LanMinRate;
                    MaxRate = Driver->ListenLimits.LanMaxRate;
                } else {
                    MinRate = Driver->ListenLimits.MinRate;
                    MaxRate = Driver->ListenLimits.MaxRate;
                }
            }
        } else {
            Step = Driver->ListenLimits.Step;
            GoodTrip = Driver->ListenLimits.GoodTrip;
            BadTrip = Driver->ListenLimits.BadTrip;
            if (_lan_mode == 1) {
                MinRate = Driver->ListenLimits.LanMinRate;
                MaxRate = Driver->ListenLimits.LanMaxRate;
            } else {
                MinRate = Driver->ListenLimits.MinRate;
                MaxRate = Driver->ListenLimits.MaxRate;
            }
        }
        if (Driver->MaxClientRate > MaxRate)
            Driver->MaxClientRate = MaxRate;
        else if (Driver->MaxClientRate < MinRate)
            Driver->MaxClientRate = MinRate;

        FLOAT WorstTrip = 0.f;
        for (INT i = 0; i < Driver->ClientConnections.Num(); i++) {
            UNetConnection *Connection = Driver->ClientConnections(i);
            if (WorstTrip < Connection->RoundTrip)
                WorstTrip = Connection->RoundTrip;
        }
        if (WorstTrip > BadTrip)
            Driver->MaxClientRate = MinRate;
        else if (WorstTrip > GoodTrip) {
            if (Driver->MaxClientRate > MinRate)
                Driver->MaxClientRate = (WorstTrip - GoodTrip) * (MinRate - MaxRate)
                    / (BadTrip - GoodTrip) + MaxRate;
        } else if (Driver->ClientConnections.Num() > 0 && Driver->MaxClientRate < MaxRate)
            Driver->MaxClientRate += Step / Driver->ClientConnections.Num();

        if (appSeconds() - Driver->PingResetTime < PING_SETTLE_SECONDS)
            Driver->MaxClientRate = MaxRate;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_UpdateNetSpeed(UNetConnection *First, UNetConnection *Second)
{
    First->UpdateNetSpeed();
    Second->UpdateNetSpeed();
}
