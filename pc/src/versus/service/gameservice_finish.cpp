// gameservice_finish.cpp -- the end of a match as the game service sees it

#include "gameservice_match.h"
#include "../ubi/ubi_globals.h"
#include "gameservice.h"

// UGameServiceSubsystem::MatchFinished
void UGameServiceSubsystem::MatchFinished(AGameReplicationInfo *GRI)
{
    if (GMatchCancelled) {
        GameInfo = 0;
        PlayerCount = 0;
        ResultsTimeout = GNever;
        return;
    }
    INT Sent = 0;
    if (GameInfo && PlayerCount > 1) {
        if (Client->State == UBI_LADDER_MATCH) {
            SendSession();
            SendObjectives();
        }
        Sent = SendResults(0);
    }
    if (!Sent)
        Client->CreateRoomFailed();
    GameInfo = 0;
    PlayerCount = 0;
    ResultsTimeout = GNever;
}

// Scaffolding for the link, not part of the unit.
void Driver_MatchFinished(UGameServiceSubsystem *Service, AGameReplicationInfo **GRIs)
{
    Service->UGameServiceSubsystem::MatchFinished(GRIs[1]);
}

// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so MatchFinished names this file as ltcg_context.

// The link reads the functions below as context. Other sources record them.

extern FLOAT GMatchRequestTimeout;

// FUbiClient::CreateRoomFailed
void FUbiClient::CreateRoomFailed()
{
    INT i;
    for (i = Requests.Num() - 1; i >= 0; i--)
        if (Requests(i).Type == 3)
            break;
    if (i < 0) {
        SendLeaveGroup(0, 0);
        return;
    }
    SendLeaveGroup(Room.RoomId, GetLobbyId());
    Requests(i).Timeout = appSeconds() + GMatchRequestTimeout;
    if (State == UBISTATE_Hosting) {
        INT Index = Requests.AddZeroed();
        Requests(Index).Type = 4;
        Requests(Index).Timeout = appSeconds() + GMatchRequestTimeout;
    }
}
