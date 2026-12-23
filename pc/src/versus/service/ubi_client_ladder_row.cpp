// ubi_client_ladder_row.cpp -- one player's row of the shown ladder
//
// Class, method and record names are ours; the column names are the service's.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"
#include "ubi_ladder.h"

#define LADDER_NAME_LENGTH 0x10

// FUbiClient::ReadLadderRow
void FUbiClient::ReadLadderRow(const FUbiLadderAnswer *Answer, INT Row)
{
    FLadderRow &Entry = (*Answer->Rows)(Row);
    INT Query = Answer->Query;
    ANSICHAR Text[0x81];
    GetLadderResultText(Query, "ALIAS", Text);
    Text[LADDER_NAME_LENGTH] = 0;
    {
        FString Name(Text);
        Entry.Name = Name;
    }
    if (Answer->Role == 0) {
        GetLadderResultNumber(Query, "QUERY_RANK", &Entry.Spy.Rank);
        GetLadderResultNumber(Query, "SPY_LEVEL", &Entry.Spy.Level);
        GetLadderResultNumber(Query, "SPY_SCORE", &Entry.Spy.Score);
        GetLadderResultNumber(Query, "SPY_GAMES", &Entry.Spy.NumGames);
        GetLadderResultNumber(Query, "SPY_WON", &Entry.Spy.NumWon);
        GetLadderResultNumber(Query, "SPY_WINRATIO", &Entry.Spy.WinRatio);
        GetLadderResultNumber(Query, "SPY_TIME", &Entry.Spy.Time);
    } else if (Answer->Role == 1) {
        GetLadderResultNumber(Query, "QUERY_RANK", &Entry.Mercenary.Rank);
        GetLadderResultNumber(Query, "SEN_LEVEL", &Entry.Mercenary.Level);
        GetLadderResultNumber(Query, "SEN_SCORE", &Entry.Mercenary.Score);
        GetLadderResultNumber(Query, "SEN_GAMES", &Entry.Mercenary.NumGames);
        GetLadderResultNumber(Query, "SEN_WON", &Entry.Mercenary.NumWon);
        GetLadderResultNumber(Query, "SEN_WINRATIO", &Entry.Mercenary.WinRatio);
        GetLadderResultNumber(Query, "SEN_TIME", &Entry.Mercenary.Time);
    } else {
        GetLadderResultNumber(Query, "GLOBAL_RANK", &Entry.Total.Rank);
        GetLadderResultNumber(Query, "GEN_LEVEL", &Entry.Total.Level);
        GetLadderResultNumber(Query, "GEN_SCORE", &Entry.Total.Score);
        GetLadderResultNumber(Query, "GEN_GAMES", &Entry.Total.NumGames);
        GetLadderResultNumber(Query, "GEN_WON", &Entry.Total.NumWon);
        GetLadderResultNumber(Query, "GEN_WINRATIO", &Entry.Total.WinRatio);
        GetLadderResultNumber(Query, "GEN_TIME", &Entry.Total.Time);
        GetLadderResultNumber(Query, "SPY_TIME", &Entry.Spy.Time);
        GetLadderResultNumber(Query, "SEN_TIME", &Entry.Mercenary.Time);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ReadLadderRow(FUbiClient *Client, const FUbiLadderAnswer *Answer, INT Row)
{
    Client[0].ReadLadderRow(Answer, Row);
    Client[1].ReadLadderRow(Answer + 1, Row + 1);
}
