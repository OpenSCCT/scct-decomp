// gameservice_finish_link.cpp -- FUbiClient::CreateRoomFailed as link context
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so MatchFinished names this file as ltcg_context.
#include "gameservice.h"

extern FLOAT GMatchRequestTimeout;

// FUbiClient::CreateRoomFailed
void FUbiClient::CreateRoomFailed()
{
    INT i;
    for (i = Requests.Num() - 1; i >= 0; i--)
        if (Requests(i).Type == 3)
            break;
    if (i < 0) {
        UnkFunc_10b3cb00(0, 0);
        return;
    }
    UnkFunc_10b3cb00(Room.RoomId, GetLobbyId());
    Requests(i).Timeout = appSeconds() + GMatchRequestTimeout;
    if (State == UBISTATE_Hosting) {
        INT Index = Requests.AddZeroed();
        Requests(Index).Type = 4;
        Requests(Index).Timeout = appSeconds() + GMatchRequestTimeout;
    }
}
