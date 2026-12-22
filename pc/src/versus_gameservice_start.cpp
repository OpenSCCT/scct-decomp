// versus_gameservice_start.cpp -- the start of a match as the game service sees it
#include "versus_gameservice_match.h"

// UGameServiceSubsystem::StartMatch
void UGameServiceSubsystem::StartMatch(AGameReplicationInfo *GRI)
{
    GameInfo = GRI;
    PlayerCount = 0;
    INT Count = GRI->PRIArray.Num();
    for (INT i = 0; i < Count; i++) {
        APlayerReplicationInfo *PRI = GRI->PRIArray(i);
        if (!PRI->bOnlySpectator) {
            PlayerCount++;
            if (Client->unk_157c == UBI_LADDER_MATCH)
                SetPlayerGadgets(PRI);
        }
    }
    if (Client->unk_157c == UBI_LADDER_MATCH) {
        Client->UnkFunc_10b3cb20(Client->unk_83c, Client->GetLobbyId(), 0);
        if (PlayerCount > 1)
            SendLadderStats();
    }
    Results.Empty(4);
}

// Scaffolding for the link, not part of the unit.
void Driver_StartMatch(UGameServiceSubsystem *Service, AGameReplicationInfo **GRIs)
{
    Service->UGameServiceSubsystem::StartMatch(GRIs[1]);
}
