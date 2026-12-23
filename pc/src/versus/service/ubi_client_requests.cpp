// ubi_client_requests.cpp -- the queries the ubi.com client waits for
//
// Class, method and constant names are ours; the column names are the service's.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"
#include "../ubi/ubi_globals.h"
#include "gameservice_subsystem.h"

// Seconds to wait for each type of request.

// FUbiClient::AddCreateRoomRequest
void FUbiClient::AddCreateRoomRequest(INT Query)
{
    INT Index = Requests.AddZeroed();
    Requests(Index).Type = UBIREQ_CreateRoom;
    Requests(Index).Timeout = appSeconds() + GRequestTimeouts[UBIREQ_CreateRoom];
    Requests(Index).Room.Query = Query;
}

// FUbiClient::RequestStandings: asks for the player's own columns of one ladder.
void FUbiClient::RequestStandings(INT Ladder, INT Attempt)
{
    UnkFunc_10b3cca0(UBI_GAME_NAME, 0, Ladder);
    const ANSICHAR *Name = appToAnsi(*Owner->Accounts(Owner->CurrentAccount).Name, 0);
    UnkFunc_10b3ccc0(&Name, 1);
    const ANSICHAR *Columns[6] = {
        "GEN_LEVEL", "GEN_SCORE", "SPY_SCORE", "SEN_SCORE", "GEN_GAMES", "NB_DISC"
    };
    UnkFunc_10b3cd20(Columns, 6);
    INT Query = UnkFunc_10b3cc90();
    if (Query)
        AddStandingsRequest(Query, Attempt + 1, 2, Ladder);
}

// FUbiClient::TickStandings: moves the time of the next update, ten minutes at a time.
void FUbiClient::TickStandings()
{
    FLOAT Now = appSeconds();
    if (Now > Standings[0].UpdateTime)
        Standings[0].UpdateTime = Now + GStandingsInterval;
}

// FUbiClient::CreateRoomFailed
void FUbiClient::CreateRoomFailed()
{
    INT i;
    for (i = Requests.Num() - 1; i >= 0; i--) {
        if (Requests(i).Type == UBIREQ_CreateRoom)
            break;
    }
    UnkFunc_10b3cb70();
    if (i < 0) {
        if (Scores.Num() == 4)
            Owner->NotifyMatchEvent(EVTGS_MATCH_RESULT_RECEIVED);
        else
            Owner->NotifyMatchEvent(EVTGS_MATCH_RESULT_UNAVAILABLE);
        return;
    }
    UnkFunc_10b3cb90(Room.RoomId, GetLobbyId());
    Requests(i).Timeout = (FLOAT)appSeconds() + 10.0f;
    if (State == UBISTATE_Hosting) {
        INT Index = Requests.AddZeroed();
        Requests(Index).Type = UBIREQ_CreateRoomAnswer;
        Requests(Index).Timeout = appSeconds() + GRequestTimeouts[UBIREQ_CreateRoomAnswer];
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Requests(FUbiClient *Client, INT *Values)
{
    Client->AddCreateRoomRequest(Values[0]);
    Client->RequestStandings(Values[2], Values[3]);
    Client->TickStandings();
    Client->CreateRoomFailed();
    Client[1].AddCreateRoomRequest(Values[2]);
    Client[1].RequestStandings(Values[4], Values[5]);
    Client[1].TickStandings();
    Client[1].CreateRoomFailed();
}
