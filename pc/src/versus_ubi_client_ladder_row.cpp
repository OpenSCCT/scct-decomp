// versus_ubi_client_ladder_row.cpp -- one player's row of the shown ladder
//
// Class, method and record names are ours; the column names are the service's.
#include "versus_build.h"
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
        UnkFunc_10b3cd70(Query, "QUERY_RANK", &Entry.Spy.Rank);
        UnkFunc_10b3cd70(Query, "SPY_LEVEL", &Entry.Spy.Level);
        UnkFunc_10b3cd70(Query, "SPY_SCORE", &Entry.Spy.Score);
        UnkFunc_10b3cd70(Query, "SPY_GAMES", &Entry.Spy.NumGames);
        UnkFunc_10b3cd70(Query, "SPY_WON", &Entry.Spy.NumWon);
        UnkFunc_10b3cd70(Query, "SPY_WINRATIO", &Entry.Spy.WinRatio);
        UnkFunc_10b3cd70(Query, "SPY_TIME", &Entry.Spy.Time);
    } else if (Answer->Role == 1) {
        UnkFunc_10b3cd70(Query, "QUERY_RANK", &Entry.Mercenary.Rank);
        UnkFunc_10b3cd70(Query, "SEN_LEVEL", &Entry.Mercenary.Level);
        UnkFunc_10b3cd70(Query, "SEN_SCORE", &Entry.Mercenary.Score);
        UnkFunc_10b3cd70(Query, "SEN_GAMES", &Entry.Mercenary.NumGames);
        UnkFunc_10b3cd70(Query, "SEN_WON", &Entry.Mercenary.NumWon);
        UnkFunc_10b3cd70(Query, "SEN_WINRATIO", &Entry.Mercenary.WinRatio);
        UnkFunc_10b3cd70(Query, "SEN_TIME", &Entry.Mercenary.Time);
    } else {
        UnkFunc_10b3cd70(Query, "GLOBAL_RANK", &Entry.Total.Rank);
        UnkFunc_10b3cd70(Query, "GEN_LEVEL", &Entry.Total.Level);
        UnkFunc_10b3cd70(Query, "GEN_SCORE", &Entry.Total.Score);
        UnkFunc_10b3cd70(Query, "GEN_GAMES", &Entry.Total.NumGames);
        UnkFunc_10b3cd70(Query, "GEN_WON", &Entry.Total.NumWon);
        UnkFunc_10b3cd70(Query, "GEN_WINRATIO", &Entry.Total.WinRatio);
        UnkFunc_10b3cd70(Query, "GEN_TIME", &Entry.Total.Time);
        UnkFunc_10b3cd70(Query, "SPY_TIME", &Entry.Spy.Time);
        UnkFunc_10b3cd70(Query, "SEN_TIME", &Entry.Mercenary.Time);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ReadLadderRow(FUbiClient *Client, const FUbiLadderAnswer *Answer, INT Row)
{
    Client[0].ReadLadderRow(Answer, Row);
    Client[1].ReadLadderRow(Answer + 1, Row + 1);
}
