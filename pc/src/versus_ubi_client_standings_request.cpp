// versus_ubi_client_standings_request.cpp -- the ubi.com client's wait for its own standings
//
// Class, method and constant names are ours.
#include "versus_build.h"
#include "versus_ubi_client.h"

// Seconds to wait for each type of request, and seconds more for each attempt before this one.
extern FLOAT GRequestTimeouts[UBIREQ_Max];
extern FLOAT GRequestRetryDelays[UBIREQ_Max];

// FUbiClient::AddStandingsRequest
void FUbiClient::AddStandingsRequest(INT Query, INT Attempt, INT C, INT Ladder)
{
    INT Index = Requests.AddZeroed();
    Requests(Index).Type = UBIREQ_Standings;
    Requests(Index).Timeout = appSeconds() + GRequestTimeouts[UBIREQ_Standings];
    FUbiRequest *Request = &Requests(Index);
    Request->Timeout = appSeconds() + Attempt * GRequestRetryDelays[UBIREQ_Standings];
    Request->unk_8 = Attempt;
    Request->unk_c = Query;
    Request->unk_10 = C;
    Request->unk_14 = Ladder;
}
