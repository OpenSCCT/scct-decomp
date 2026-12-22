// versus_gameservice_finish_link.cpp -- FGameServiceClient::CreateRoomFailed as link context
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so MatchFinished names this file as ltcg_context.
#include "versus_gameservice.h"

extern FLOAT GMatchRequestTimeout;

// FGameServiceClient::CreateRoomFailed
void FGameServiceClient::CreateRoomFailed()
{
    INT i;
    for (i = Requests.Num() - 1; i >= 0; i--)
        if (Requests(i).Type == 3)
            break;
    if (i < 0) {
        UnkFunc_10b3cb00(0, 0);
        return;
    }
    UnkFunc_10b3cb00(unk_83c, GetLobbyId());
    Requests(i).Timeout = appSeconds() + GMatchRequestTimeout;
    if (unk_157c == 4) {
        INT Index = Requests.AddZeroed();
        Requests(Index).Type = 4;
        Requests(Index).Timeout = appSeconds() + GMatchRequestTimeout;
    }
}
