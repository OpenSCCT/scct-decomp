// ubi_client_standings_request.cpp -- the ubi.com client's wait for its own standings
//
// Class, method and constant names are ours.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"
#include "../ubi/ubi_globals.h"

// Seconds to wait for each type of request, and seconds more for each attempt before this one.

// FUbiClient::AddStandingsRequest
void FUbiClient::AddStandingsRequest(INT Query, INT Attempt, INT C, INT Ladder)
{
    INT Index = Requests.AddZeroed();
    Requests(Index).Type = UBIREQ_Standings;
    Requests(Index).Timeout = appSeconds() + GRequestTimeouts[UBIREQ_Standings];
    FUbiRequest *Request = &Requests(Index);
    // The parentheses round the cast are needed: the compiler keeps them, and stores the sum later.
    Request->Timeout = ((FLOAT)appSeconds()) + Attempt * GRequestRetryDelays[UBIREQ_Standings];
    Request->Standing.Attempt = Attempt;
    Request->Standing.Query = Query;
    Request->Standing.Standing = C;
    Request->Standing.Ladder = Ladder;
}

// Scaffolding for the link, not part of the unit.
void Driver_AddStandingsRequest(FUbiClient *Client, const INT *Values)
{
    Client[0].AddStandingsRequest(Values[0], Values[1], Values[2], Values[3]);
    Client[1].AddStandingsRequest(Values[4], Values[5], Values[6], Values[7]);
}
