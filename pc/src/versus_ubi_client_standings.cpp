// versus_ubi_client_standings.cpp -- the player's own ladder standings in the ubi.com client
//
// Class, method and record names are ours; the column names are the service's.
#include "versus_build.h"
#include "versus_ubi_client.h"

// FUbiClient::ReadStanding: reads one ladder's columns of a query's answer.
void FUbiClient::ReadStanding(const FUbiStandingAnswer *Answer)
{
    const ANSICHAR *Name = Answer->Name;
    FUbiStanding *Standing = &Standings[Answer->Ladder];
    UnkFunc_10b3cd70(Name, "GEN_GAMES", &Standing->NumGames);
    UnkFunc_10b3cd70(Name, "NB_DISC", &Standing->NumDisconnections);
    UnkFunc_10b3cd70(Name, "GEN_SCORE", &Standing->Score);
    UnkFunc_10b3cd70(Name, "GEN_LEVEL", &Standing->Level);
    UnkFunc_10b3cd70(Name, "SPY_SCORE", &Standing->SpyScore);
    UnkFunc_10b3cd70(Name, "SEN_SCORE", &Standing->MercenaryScore);
}

// FUbiClient::AddMatchResult: adds a finished match to a standing that is known.
void FUbiClient::AddMatchResult(INT Ladder, const FUbiMatchResult *Result)
{
    FUbiStanding *Standing = &Standings[Ladder];
    if (Standing->Level >= 0) {
        Standing->NumGames += Result->NumGames;
        Standing->NumDisconnections += Result->NumDisconnections;
        if (Result->bSpy)
            Standing->SpyScore += Result->SpyScore;
        else
            Standing->MercenaryScore += Result->MercenaryScore;
        Standing->Score += Result->Score;
        Standing->Level += Result->Level;
    }
}

// FUbiClient::UpdateHostStanding: puts the host's level and reliability in the room's description.
void FUbiClient::UpdateHostStanding()
{
    if (State == 4) {
        bool bChanged = false;
        INT Level = Standings[0].Level;
        if (Level < 0)
            Level = 0;
        if (HostLevel != Level) {
            HostLevel = Level;
            bChanged = true;
        }
        INT Reliability;
        if (Standings[0].NumGames >= 10) {
            Reliability = (Standings[0].NumGames - Standings[0].NumDisconnections) * 100
                / Standings[0].NumGames;
        } else {
            Reliability = -1;
        }
        if (HostReliability != Reliability) {
            HostReliability = Reliability;
            bChanged = true;
        }
        if (bChanged)
            Owner->VirtualSlot94();
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Standings(FUbiClient *Client, FUbiStandingAnswer *Answer, FUbiMatchResult *Result, INT I)
{
    Client->ReadStanding(Answer);
    Client->AddMatchResult(I, Result);
    Client->UpdateHostStanding();
    Client[1].ReadStanding(Answer + 1);
    Client[1].AddMatchResult(I + 1, Result + 1);
    Client[1].UpdateHostStanding();
}
