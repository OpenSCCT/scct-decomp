// versus_gameservice_finish.cpp -- the end of a match as the game service sees it
#include "versus_gameservice_match.h"

extern BYTE GMatchCancelled;                     // 0x10c923bc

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
        if (Client->unk_157c == UBI_LADDER_MATCH) {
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
