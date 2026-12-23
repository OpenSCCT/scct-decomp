// game_service_results.cpp -- the players' results of a match and what the service is told
#include "gameservice_match.h"

// UGameServiceSubsystem::AddResult
void UGameServiceSubsystem::AddResult(APlayerReplicationInfo *PRI, BYTE bLeft)
{
    if (GameInfo && PRI && PRI->Team && !PRI->bOnlySpectator) {
        INT Index = Results.AddZeroed();
        appStrncpy(Results(Index).Name, *PRI->PlayerName, 0x10);
        Results(Index).Team = PRI->Team->TeamIndex;
        if (bLeft)
            Results(Index).LeaveTime = appSeconds();
        else
            Results(Index).LeaveTime = GNever;
        Results(Index).TimePlayed = GameInfo->TimeLimit * 60 - GameInfo->RemainingTime;
        Results(Index).GlobalLevel = PRI->GlobalLevel;
        Results(Index).GlobalScore = PRI->GlobalScore;
        Results(Index).Kills = PRI->Kills;
        Results(Index).Deaths = PRI->Deaths;
        Results(Index).NumObjectives = PRI->iNbObjectivesTaken;
        Results(Index).Gadgets = PRI->selGadgets;
    }
}

// UGameServiceSubsystem::NotifyPlayerDisconnection
void UGameServiceSubsystem::NotifyPlayerDisconnection(APlayerReplicationInfo *PRI)
{
    if (Client->Room.bValid) {
        if (!PRI->bOnlySpectator) {
            AddResult(PRI, 1);
            if (GameInfo && Results.Num() == 1)
                ResultsTimeout = appSeconds() + GDisconnectionDelay;
        }
    }
}

// UGameServiceSubsystem::IsResultsTimeOver
UBOOL UGameServiceSubsystem::IsResultsTimeOver()
{
    return GameInfo && (FLOAT)appSeconds() > ResultsTimeout;
}

// UGameServiceSubsystem::SendMatchStats
void UGameServiceSubsystem::SendMatchStats(const ANSICHAR *Name)
{
    Client->UnkFunc_10b3cb50(Name, 0, GameInfo->sessionId);
    const FMapGuid &Map = unk_3923c0->Level->unk_10->Guid;
    Client->UnkFunc_10b3cb50(Name, 1, Map.A);
    Client->UnkFunc_10b3cb50(Name, 2, Map.B);
    Client->UnkFunc_10b3cb50(Name, 3, Map.C);
    Client->UnkFunc_10b3cb50(Name, 4, Map.D);
    Client->UnkFunc_10b3cb50(Name, 15, 0);
    Client->UnkFunc_10b3cb50(Name, 16, 0);
    Client->UnkFunc_10b3cb50(Name, 18, Client->Room.LadderGame && PlayerCount == 4);
}

// Scaffolding for the link, not part of the unit.
INT Driver_Results(UGameServiceSubsystem *Service, APlayerReplicationInfo **PRIs, INT Index)
{
    Service->UGameServiceSubsystem::NotifyPlayerDisconnection(PRIs[1]);
    if (Service->IsResultsTimeOver())
        for (INT i = 0; i < Index; i++)
            Service->AddResult(PRIs[i], 0);
    ANSICHAR Name[0x10];
    appToAnsi(*PRIs[Index]->PlayerName, Name);
    Service->SendMatchStats(Name);
    Service->SendMatchStats(Name + 1);
    return Service->IsResultsTimeOver();
}
