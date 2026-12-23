// gameservice_ladder.cpp -- the game service's questions about the ladder
#include "gameservice.h"


static const ANSICHAR GAME_NAME[] = "SPLINTERCELL3PCADVERS";

// UGameServiceSubsystem::SetLadderColumns: names the columns the answer is to have.
void UGameServiceSubsystem::SetLadderColumns(INT Team)
{
    if (Team == 0) {
        const ANSICHAR *Columns[8];
        Columns[1] = "QUERY_RANK";
        Columns[2] = "SPY_LEVEL";
        Columns[3] = "SPY_SCORE";
        Columns[4] = "SPY_GAMES";
        Columns[5] = "SPY_WON";
        Columns[6] = "SPY_WINRATIO";
        Columns[7] = "SPY_TIME";
        Columns[0] = "ALIAS";
        Client->UnkFunc_10b3cd20(Columns, 8);
    } else if (Team == 1) {
        const ANSICHAR *Columns[8];
        Columns[1] = "QUERY_RANK";
        Columns[2] = "SEN_LEVEL";
        Columns[3] = "SEN_SCORE";
        Columns[4] = "SEN_GAMES";
        Columns[5] = "SEN_WON";
        Columns[6] = "SEN_WINRATIO";
        Columns[7] = "SEN_TIME";
        Columns[0] = "ALIAS";
        Client->UnkFunc_10b3cd20(Columns, 8);
    } else {
        const ANSICHAR *Columns[10];
        Columns[1] = "GLOBAL_RANK";
        Columns[2] = "GEN_LEVEL";
        Columns[3] = "GEN_SCORE";
        Columns[4] = "GEN_GAMES";
        Columns[5] = "GEN_WON";
        Columns[6] = "GEN_WINRATIO";
        Columns[7] = "GEN_TIME";
        Columns[8] = "SPY_TIME";
        Columns[9] = "SEN_TIME";
        Columns[0] = "ALIAS";
        Client->UnkFunc_10b3cd20(Columns, 10);
    }
}

// UGameServiceSubsystem::LadderSta_GetPlayersInfo: asks for the standings of the listed players.
void UGameServiceSubsystem::LadderSta_GetPlayersInfo(TArray<FGsLadderInfo> &LadderInfos)
{
    INT Count = LadderInfos.Num();
    if (Count == 0) {
        NotifyStatEvent(EVTGS_STAT_REQUESTFAILED);
    } else {
        const ANSICHAR **Names = (const ANSICHAR **)GMalloc->Malloc(Count * sizeof(ANSICHAR *),
                                                                    L"GAMESERVICE");
        ANSICHAR(*Buffers)[0x10] = (ANSICHAR(*)[0x10])GMalloc->Malloc(Count * sizeof(*Buffers),
                                                                      L"GAMESERVICE");
        for (INT i = 0; i < Count; i++) {
            ANSICHAR *Buffer = Buffers[i];
            strcpy(Buffer, appToAnsi(*LadderInfos(i).Gamertag, 0));
            Names[i] = Buffer;
        }
        Client->UnkFunc_10b3cca0(GAME_NAME, 0, Client->LadderGameMode);
        Client->UnkFunc_10b3cce0(Names, Count);
        if (Client->LadderTeam != 2)
            Client->UnkFunc_10b3cd10(Client->LadderTeam == 0 ? "SPY_SCORE" : "SEN_SCORE", 0);
        SetLadderColumns(Client->LadderTeam);
        INT Id = Client->UnkFunc_10b3cc90();
        GMalloc->Free(Names);
        GMalloc->Free(Buffers);
        if (!Id)
            NotifyStatEvent(EVTGS_STAT_REQUESTFAILED);
        else
            Client->AddLadderRequest(Id, &LadderInfos, Client->LadderTeam, Client->LadderGameMode);
    }
}

// UGameServiceSubsystem::LadderSta_GetNumBlockInfo: asks for the standings from a rank on.
void UGameServiceSubsystem::LadderSta_GetNumBlockInfo(TArray<FGsLadderInfo> &LadderInfos, INT Rank,
                                                      INT NbPlayers)
{
    Client->UnkFunc_10b3cca0(GAME_NAME, 0, Client->LadderGameMode);
    Client->UnkFunc_10b3cd00(Rank, NbPlayers);
    if (Client->LadderTeam != 2)
        Client->UnkFunc_10b3cd10(Client->LadderTeam == 0 ? "SPY_SCORE" : "SEN_SCORE", 0);
    SetLadderColumns(Client->LadderTeam);
    INT Id = Client->UnkFunc_10b3cc90();
    if (!Id) {
        NotifyStatEvent(EVTGS_STAT_REQUESTFAILED);
        return;
    }
    Client->AddLadderRequest(Id, &LadderInfos, Client->LadderTeam, Client->LadderGameMode);
}

// UGameServiceSubsystem::LadderSta_GetPlayerBlockInfo: asks for the standings around a player.
void UGameServiceSubsystem::LadderSta_GetPlayerBlockInfo(TArray<FGsLadderInfo> &LadderInfos,
                                                         const TCHAR *Name, INT NbPlayers)
{
    Client->UnkFunc_10b3cca0(GAME_NAME, 0, Client->LadderGameMode);
    Client->UnkFunc_10b3ccb0(appToAnsi(Name, 0), NbPlayers);
    if (Client->LadderTeam != 2)
        Client->UnkFunc_10b3cd10(Client->LadderTeam == 0 ? "SPY_SCORE" : "SEN_SCORE", 0);
    SetLadderColumns(Client->LadderTeam);
    INT Id = Client->UnkFunc_10b3cc90();
    if (!Id) {
        NotifyStatEvent(EVTGS_STAT_REQUESTFAILED);
        return;
    }
    Client->AddLadderRequest(Id, &LadderInfos, Client->LadderTeam, Client->LadderGameMode);
}

// UGameServiceSubsystem::LadderDyn_GetPlayerScore
INT UGameServiceSubsystem::LadderDyn_GetPlayerScore(INT Team, INT GameMode)
{
    return Client->Standings[GameMode].GetScore(Team);
}

// UGameServiceSubsystem::LadderDyn_GetPlayerLevel: 1 while the level is not known.
INT UGameServiceSubsystem::LadderDyn_GetPlayerLevel(INT Team, INT GameMode)
{
    INT Level = Client->Standings[GameMode].Level;
    if (Level == -1)
        Level = 1;
    return Level;
}

// UGameServiceSubsystem::LadderDyn_GetPlayersCount
INT UGameServiceSubsystem::LadderDyn_GetPlayersCount(INT GameMode)
{
    return Client->Standings[GameMode].NumPlayers;
}

// UGameServiceSubsystem::LadderDyn_GetPlayerFinishedGamesRatio
INT UGameServiceSubsystem::LadderDyn_GetPlayerFinishedGamesRatio()
{
    return Client->GetFinishedPercent();
}

// UGameServiceSubsystem::Ladder_SetOptions
void UGameServiceSubsystem::Ladder_SetOptions(INT Team, INT GameMode)
{
    Client->SetLadder(Team, GameMode);
}

// UGameServiceSubsystem::LadderSta_GetPlayersCount
INT UGameServiceSubsystem::LadderSta_GetPlayersCount(INT GameMode)
{
    return Client->LadderSizes[GameMode];
}

// Scaffolding for the link, not part of the unit.
void Driver_Ladder(UGameServiceSubsystem *Service, TArray<FGsLadderInfo> *Infos, const TCHAR *Name,
                   INT Index)
{
    Service->UGameServiceSubsystem::LadderSta_GetPlayersInfo(Infos[Index]);
    Service->UGameServiceSubsystem::LadderSta_GetNumBlockInfo(Infos[1], Index, Index + 7);
    Service->UGameServiceSubsystem::LadderSta_GetPlayerBlockInfo(Infos[2], Name, Index);
}
