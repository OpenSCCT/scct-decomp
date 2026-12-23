// versus_ubi_client_standings.cpp -- the player's own ladder standings in the ubi.com client
//
// Class, method and record names are ours; the column names are the service's.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"
#include "versus_gameservice_subsystem.h"

// FUbiClient::ReadStanding: reads one ladder's columns of a query's answer.
void FUbiClient::ReadStanding(const FUbiStandingAnswer *Answer)
{
    INT Query = Answer->Query;
    FUbiStanding *Standing = &Standings[Answer->Ladder];
    ReadQueryInt(Query, "GEN_GAMES", &Standing->NumGames);
    ReadQueryInt(Query, "NB_DISC", &Standing->NumDisconnections);
    ReadQueryInt(Query, "GEN_SCORE", &Standing->Score);
    ReadQueryInt(Query, "GEN_LEVEL", &Standing->Level);
    ReadQueryInt(Query, "SPY_SCORE", &Standing->SpyScore);
    ReadQueryInt(Query, "SEN_SCORE", &Standing->MercenaryScore);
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
        if (MatchInfo.HostLevel != Level) {
            MatchInfo.HostLevel = Level;
            bChanged = true;
        }
        INT Reliability;
        if (Standings[0].NumGames >= 10) {
            Reliability = (Standings[0].NumGames - Standings[0].NumDisconnections) * 100
                / Standings[0].NumGames;
        } else {
            Reliability = -1;
        }
        if (MatchInfo.HostReliability != Reliability) {
            MatchInfo.HostReliability = Reliability;
            bChanged = true;
        }
        if (bChanged)
            Owner->UpdateMatch();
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
