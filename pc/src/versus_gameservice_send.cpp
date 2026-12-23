// versus_gameservice_send.cpp -- sending the results of a match to the service
#include "versus_gameservice_match.h"

// UGameServiceSubsystem::SendResults: tells the service how each player did and returns how many
// players it told about, or 0 if it told nothing.
// FAKEMATCH: the loop over Results copies its counter. The original reads the array through
// something that takes the index by value; a plain loop swaps two registers in its addresses.
INT UGameServiceSubsystem::SendResults(BYTE bAborted)
{
    INT Elapsed = GameInfo->TimeLimit * 60 - GameInfo->RemainingTime;
    BYTE bPlaying = 1;
    INT Spectators = 0;
    for (INT i = 0; i < GameInfo->PRIArray.Num(); i++) {
        APlayerReplicationInfo *PRI = GameInfo->PRIArray(i);
        if (PRI->bOnlySpectator) {
            Spectators++;
            if (!appStricmp(*PRI->PlayerName, *Accounts(CurrentAccount).Name)) {
                bPlaying = 0;
                break;
            }
        }
    }
    INT Sent = 0;
    if (bPlaying && (!bAborted || Client->State == UBI_LADDER_MATCH)) {
        ANSICHAR Name[0x10];
        APlayerReplicationInfo *Player = 0;
        for (INT i = 0; i < GameInfo->PRIArray.Num(); i++) {
            APlayerReplicationInfo *PRI = GameInfo->PRIArray(i);
            appToAnsi(*PRI->PlayerName, Name);
            if (!appStricmp(*PRI->PlayerName, Client->Room.HostName)) {
                Player = GameInfo->PRIArray(i);
                break;
            }
        }
        if (!Player)
            return 0;
        for (INT i = 0; i < GameInfo->PRIArray.Num(); i++) {
            APlayerReplicationInfo *PRI = GameInfo->PRIArray(i);
            if (!PRI->bOnlySpectator) {
                appToAnsi(*PRI->PlayerName, Name);
                SendMatchStats(Name);
                INT Team = PRI->Team->TeamIndex;
                Client->UnkFunc_10b3cb50(Name, 6, Team == 1);
                Client->UnkFunc_10b3cb50(Name, 7, PRI->selGadgets);
                Client->UnkFunc_10b3cb50(Name, 10, PRI->Kills);
                Client->UnkFunc_10b3cb50(Name, 11, PRI->Deaths);
                Client->UnkFunc_10b3cb50(Name, 12, PRI->iNbObjectivesTaken);
                Client->UnkFunc_10b3cb50(Name, 13, Elapsed);
                Client->UnkFunc_10b3cb50(Name, 8, GameInfo->WinningTeam == 0xff ? 0
                                              : GameInfo->WinningTeam == Team ? 1 : -1);
                INT bPresent;
                INT Status;
                if (Player == PRI) {
                    Status = !bAborted;
                    bPresent = 1;
                } else {
                    Status = 1;
                    bPresent = 0;
                }
                Client->UnkFunc_10b3cb50(Name, 9, Status);
                Client->UnkFunc_10b3cb50(Name, 5, bPresent);
                Client->UnkFunc_10b3cb50(Name, 14, GameInfo->GetEndReason(!bAborted));
                Client->UnkFunc_10b3cb50(Name, 17, Spectators);
                Sent++;
            }
        }
        for (INT Index = 0; Index < Results.Num(); Index++) {
            const INT i = Index;
            appToAnsi(Results(i).Name, Name);
            INT Team = Results(i).unk_20;
            SendMatchStats(Name);
            Client->UnkFunc_10b3cb50(Name, 5, 0);
            Client->UnkFunc_10b3cb50(Name, 6, Team == 1);
            Client->UnkFunc_10b3cb50(Name, 7, Results(i).unk_40);
            Client->UnkFunc_10b3cb50(Name, 10, Results(i).unk_34);
            Client->UnkFunc_10b3cb50(Name, 11, Results(i).unk_38);
            Client->UnkFunc_10b3cb50(Name, 12, Results(i).unk_3c);
            Client->UnkFunc_10b3cb50(Name, 13, Results(i).unk_30);
            Client->UnkFunc_10b3cb50(Name, 8, GameInfo->WinningTeam == 0xff ? 0
                                              : GameInfo->WinningTeam == Team ? 1 : -1);
            Client->UnkFunc_10b3cb50(Name, 9, 0);
            Client->UnkFunc_10b3cb50(Name, 14, GameInfo->GetEndReason());
            Client->UnkFunc_10b3cb50(Name, 17, Spectators);
            Sent++;
        }
        INT Lobby = Client->GetLobbyId();
        INT Room = Client->Room.GroupId;
        if (!Client->UnkFunc_10b3cb60(Room, Lobby))
            Sent = 0;
    }
    if (bAborted) {
        ResultsTimeout = appSeconds() + GResultsDelay;
    } else {
        for (INT i = 0; i < GameInfo->PRIArray.Num(); i++) {
            APlayerReplicationInfo *PRI = GameInfo->PRIArray(i);
            if (!PRI->bOnlySpectator)
                AddResult(PRI, 0);
        }
        ResultsTimeout = GNever;
    }
    return Sent;
}

// Scaffolding for the link, not part of the unit.
INT Driver_Send(UGameServiceSubsystem *Service, INT Index)
{
    INT Sent = Service->SendResults((BYTE)Index);
    return Sent + Service->SendResults(0);
}
