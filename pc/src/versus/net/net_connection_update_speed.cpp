// net_connection_update_speed.cpp -- UNetConnection: the send rate follows the round trips
#include "../engine/game_engine_layout.h"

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
            MinRate = Driver->CONFClientLanMinNetSpeed;
            MaxRate = Driver->CONFClientLanMaxNetSpeed;
        } else {
            MinRate = Driver->CONFClientInternetMinNetSpeed;
            MaxRate = Driver->CONFClientInternetMaxNetSpeed;
        }
        if (CurrentNetSpeed > MaxRate)
            CurrentNetSpeed = MaxRate;
        else if (CurrentNetSpeed < MinRate)
            CurrentNetSpeed = MinRate;

        if (BestLag > Driver->CONFClientMaxAllowedLag)
            CurrentNetSpeed = MinRate;
        else if (BestLag > Driver->CONFClientLagToTakeAction) {
            if (CurrentNetSpeed > MinRate)
                CurrentNetSpeed = (BestLag - Driver->CONFClientLagToTakeAction) * (MinRate - MaxRate)
                    / (Driver->CONFClientMaxAllowedLag - Driver->CONFClientLagToTakeAction) + MaxRate;
        } else if (CurrentNetSpeed < MaxRate)
            CurrentNetSpeed += Driver->CONFClientNetSpeedStepUp;

        if (appSeconds() - Driver->PingResetTime < PING_SETTLE_SECONDS)
            CurrentNetSpeed = MaxRate;
    } else {
        INT Step, MinRate, MaxRate;
        FLOAT GoodTrip, BadTrip;
        if (Actor && Actor->Level) {
            if (Actor->Level->NetMode == NM_DedicatedServer) {
                Step = Driver->CONFDedicatedServerNetSpeedStepUp;
                GoodTrip = Driver->CONFDedicatedServerLagToTakeAction;
                BadTrip = Driver->CONFDedicatedServerMaxAllowedLag;
                if (_lan_mode == 1) {
                    MinRate = Driver->CONFDedicatedServerLanMinNetSpeed;
                    MaxRate = Driver->CONFDedicatedServerLanMaxNetSpeed;
                } else {
                    MinRate = Driver->CONFDedicatedServerInternetMinNetSpeed;
                    MaxRate = Driver->CONFDedicatedServerInternetMaxNetSpeed;
                }
            } else {
                Step = Driver->CONFListenServerNetSpeedStepUp;
                GoodTrip = Driver->CONFListenServerLagToTakeAction;
                BadTrip = Driver->CONFListenServerMaxAllowedLag;
                if (_lan_mode == 1) {
                    MinRate = Driver->CONFListenServerLanMinNetSpeed;
                    MaxRate = Driver->CONFListenServerLanMaxNetSpeed;
                } else {
                    MinRate = Driver->CONFListenServerInternetMinNetSpeed;
                    MaxRate = Driver->CONFListenServerInternetMaxNetSpeed;
                }
            }
        } else {
            Step = Driver->CONFListenServerNetSpeedStepUp;
            GoodTrip = Driver->CONFListenServerLagToTakeAction;
            BadTrip = Driver->CONFListenServerMaxAllowedLag;
            if (_lan_mode == 1) {
                MinRate = Driver->CONFListenServerLanMinNetSpeed;
                MaxRate = Driver->CONFListenServerLanMaxNetSpeed;
            } else {
                MinRate = Driver->CONFListenServerInternetMinNetSpeed;
                MaxRate = Driver->CONFListenServerInternetMaxNetSpeed;
            }
        }
        if (Driver->ClientRate > MaxRate)
            Driver->ClientRate = MaxRate;
        else if (Driver->ClientRate < MinRate)
            Driver->ClientRate = MinRate;

        FLOAT WorstTrip = 0.f;
        for (INT i = 0; i < Driver->ClientConnections.Num(); i++) {
            UNetConnection *Connection = Driver->ClientConnections(i);
            if (WorstTrip < Connection->BestLag)
                WorstTrip = Connection->BestLag;
        }
        if (WorstTrip > BadTrip)
            Driver->ClientRate = MinRate;
        else if (WorstTrip > GoodTrip) {
            if (Driver->ClientRate > MinRate)
                Driver->ClientRate = (WorstTrip - GoodTrip) * (MinRate - MaxRate)
                    / (BadTrip - GoodTrip) + MaxRate;
        } else if (Driver->ClientConnections.Num() > 0 && Driver->ClientRate < MaxRate)
            Driver->ClientRate += Step / Driver->ClientConnections.Num();

        if (appSeconds() - Driver->PingResetTime < PING_SETTLE_SECONDS)
            Driver->ClientRate = MaxRate;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_UpdateNetSpeed(UNetConnection *First, UNetConnection *Second)
{
    First->UpdateNetSpeed();
    Second->UpdateNetSpeed();
}
