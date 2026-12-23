// versus_ubi_client_ladder_row.cpp -- one player's row of the shown ladder
//
// Class, method and record names are ours; the column names are the service's.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"
#include "versus_ubi_ladder.h"

#define LADDER_NAME_LENGTH 0x10

// FUbiClient::ReadLadderRow
void FUbiClient::ReadLadderRow(const FUbiLadderAnswer *Answer, INT Row)
{
    FLadderRow &Entry = (*Answer->Rows)(Row);
    INT Query = Answer->Query;
    ANSICHAR Text[0x81];
    UnkFunc_10b3cd80(Query, "ALIAS", Text);
    Text[LADDER_NAME_LENGTH] = 0;
    {
        FString Name(Text);
        Entry.Name = Name;
    }
    if (Answer->Role == 0) {
        ReadQueryInt(Query, "QUERY_RANK", &Entry.Spy.Rank);
        ReadQueryInt(Query, "SPY_LEVEL", &Entry.Spy.Level);
        ReadQueryInt(Query, "SPY_SCORE", &Entry.Spy.Score);
        ReadQueryInt(Query, "SPY_GAMES", &Entry.Spy.NumGames);
        ReadQueryInt(Query, "SPY_WON", &Entry.Spy.NumWon);
        ReadQueryInt(Query, "SPY_WINRATIO", &Entry.Spy.WinRatio);
        ReadQueryInt(Query, "SPY_TIME", &Entry.Spy.Time);
    } else if (Answer->Role == 1) {
        ReadQueryInt(Query, "QUERY_RANK", &Entry.Mercenary.Rank);
        ReadQueryInt(Query, "SEN_LEVEL", &Entry.Mercenary.Level);
        ReadQueryInt(Query, "SEN_SCORE", &Entry.Mercenary.Score);
        ReadQueryInt(Query, "SEN_GAMES", &Entry.Mercenary.NumGames);
        ReadQueryInt(Query, "SEN_WON", &Entry.Mercenary.NumWon);
        ReadQueryInt(Query, "SEN_WINRATIO", &Entry.Mercenary.WinRatio);
        ReadQueryInt(Query, "SEN_TIME", &Entry.Mercenary.Time);
    } else {
        ReadQueryInt(Query, "GLOBAL_RANK", &Entry.Total.Rank);
        ReadQueryInt(Query, "GEN_LEVEL", &Entry.Total.Level);
        ReadQueryInt(Query, "GEN_SCORE", &Entry.Total.Score);
        ReadQueryInt(Query, "GEN_GAMES", &Entry.Total.NumGames);
        ReadQueryInt(Query, "GEN_WON", &Entry.Total.NumWon);
        ReadQueryInt(Query, "GEN_WINRATIO", &Entry.Total.WinRatio);
        ReadQueryInt(Query, "GEN_TIME", &Entry.Total.Time);
        ReadQueryInt(Query, "SPY_TIME", &Entry.Spy.Time);
        ReadQueryInt(Query, "SEN_TIME", &Entry.Mercenary.Time);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ReadLadderRow(FUbiClient *Client, const FUbiLadderAnswer *Answer, INT Row)
{
    Client[0].ReadLadderRow(Answer, Row);
    Client[1].ReadLadderRow(Answer + 1, Row + 1);
}
