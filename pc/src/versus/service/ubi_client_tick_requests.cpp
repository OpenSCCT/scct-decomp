// ubi_client_tick_requests.cpp -- the queries of the ubi.com client that were not answered
//
// Class, method and constant names are ours.

#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_ladder.h"
#include "../ubi/ubi_globals.h"
#include "gameservice_subsystem.h"
#include "ubi_client.h"

// Seconds until a request of each type is sent again.

// TArray::Remove: the requests can own memory.
template void TArray<FUbiRequest>::Remove(INT Index, INT Count);

// TArray::Empty: the rows own their names.
template<> void TArray<FLadderRow>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FLadderRow();
    FArray::Empty(sizeof(FLadderRow), Slack);
}

// FUbiClient::TickRequests
void FUbiClient::TickRequests()
{
    FLOAT Now = appSeconds();
    for (INT i = Requests.Num() - 1; i >= 0; i--) {
        if (Requests(i).Timeout < Now) {
            FUbiRequest &Request = Requests(i);
            switch (Request.Type) {
            case 0:
                Owner->NotifyMatchEvent(EVTLIVE_MATCH_INVALID_MATCH);
                break;
            case UBIREQ_Ladder:
                ((TArray<FLadderRow> *)Request.Ladder.Rows)->Empty(0);
                Owner->NotifyStatEvent(EVTGS_STAT_REQUESTFAILED);
                break;
            case UBIREQ_Standings:
                RequestStandings(Request.Standing.Ladder, Request.Standing.Attempt);
                break;
            case UBIREQ_CreateRoom:
                RequestStandings(0, 0);
                Owner->NotifyMatchEvent(EVTGS_MATCH_RESULT_UNAVAILABLE);
                break;
            case UBIREQ_CreateRoomAnswer:
                SendFinishMatch(Room.RoomId, GetLobbyId());
                break;
            case UBIREQ_JoinRoom:
                if (Request.Room.bCreating)
                    Owner->NotifyMatchEvent(EVTLIVE_MATCH_CREATEFAILED);
                else
                    Owner->NotifyMatchEvent(EVTLIVE_MATCH_INVALID_MATCH);
                break;
            case UBIREQ_Group:
                if (Request.Group.Kind == 4) {
                    Owner->NotifyLogonEvent(EVTLIVE_LOGON_LOGGEDIN);
                } else if (Request.Group.Attempt < 3) {
                    INT Query = Owner->SendGroup(Request.Group.Data, Request.Group.DataCount,
                        Request.Group.Kind);
                    if (Request.Group.Query == Owner->SessionQuery)
                        Owner->SessionQuery = Query;
                    if (Query) {
                        Request.Group.Query = Query;
                        Request.Group.Attempt++;
                        Requests(i).Timeout = appSeconds() + GRequestRetryDelays[Requests(i).Type];
                        continue;
                    }
                }
                break;
            }
            Requests.Remove(i);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_TickRequests(FUbiClient *Client)
{
    Client[0].TickRequests();
    Client[1].TickRequests();
}
void Driver_EmptyRows(TArray<FLadderRow> *Rows, INT *Values)
{
    Rows[0].Empty(Values[0]);
    Rows[1].Empty(0);
}

// The unit is in service/game_service_groups.cpp, whose header brings an array class that cannot be
// linked together with core/core_link.cpp. This copy only shows the link how the function takes
// its arguments. Never a unit of its own.

// The link reads the functions below as context. Other sources record them.

INT UGameServiceSubsystem::SendGroup(const INT *Values, INT Count, INT Kind)
{
    ANSICHAR Text[0x20];
    unsigned int Id;
    AlgorithmValue *Items;
    if (Values && Count)
        Items = (AlgorithmValue *)GMalloc->Malloc(Count * sizeof(AlgorithmValue), L"new");
    else
        Items = 0;
    for (INT i = 0; i < Count; i++) {
        Items[i].Value = Values[i];
        Items[i].Type = AlgorithmValue::Number;
    }
    Id = 0;
    if (Client->CallAlgorithm(Kind, Items, Count, &OnGroupAnswer, this, &Id) < 0)
        Id = 0;
    if (Items)
        GMalloc->Free(Items);
    return Id;
}

// Scaffolding for the link, not part of the unit.
void Driver_SendGroup(UGameServiceSubsystem *Service, INT *Values)
{
    Values[0] = Service->SendGroup(Values, Values[1], 1);
    Values[1] = Service->SendGroup(Values + 1, Values[2], Values[3]);
}
