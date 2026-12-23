// ubi_client_standings_answered.cpp -- the service answers a query of a ladder
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "ubi_ladder.h"
#include "gameservice_subsystem.h"

// FUbiClient::StandingsAnswered
void FUbiClient::StandingsAnswered(BYTE Result, INT Reason, INT Query)
{
    INT i;
    for (i = Requests.Num() - 1; i >= 0; i--) {
        if (Requests(i).Type == UBIREQ_Ladder && Requests(i).Ladder.Query == Query)
            break;
        if (Requests(i).Type == UBIREQ_Standings && Requests(i).Standing.Query == Query)
            break;
    }
    if (i < 0) {
        if (Result == UBI_RESULT_Ok)
            DropLadderResults(Query);
        return;
    }
    INT Event;
    if (Result == UBI_RESULT_Ok) {
        INT Size;
        INT Count;
        GetLadderSize(Query, &Size);
        GetLadderResultCount(Query, &Count);
        if (Requests(i).Type == UBIREQ_Ladder) {
            LadderSizes[Requests(i).Ladder.Ladder] = Size;
            Requests(i).Ladder.Rows->Empty(Count);
        } else {
            Standings[Requests(i).Standing.Ladder].NumPlayers = Size;
        }
        if (Count) {
            SeekLadderResult(Query, 0);
            if (Requests(i).Type == UBIREQ_Ladder) {
                Requests(i).Ladder.Rows->AddZeroed(Count);
                for (DWORD Row = 0; Row < (DWORD)Count; Row++) {
                    ReadLadderRow(&Requests(i).Ladder, Row);
                    NextLadderResult(Query);
                }
            } else {
                ReadStanding(&Requests(i).Standing);
                UpdateHostStanding();
            }
            Event = EVTGS_STAT_REQUESTCOMPLETED;
        } else {
            Event = EVTGS_STAT_USERNOTFOUND;
        }
        DropLadderResults(Query);
    } else {
        if (Requests(i).Type == UBIREQ_Ladder)
            Requests(i).Ladder.Rows->Empty(0);
        Event = EVTGS_STAT_REQUESTFAILED;
    }
    if (Requests(i).Type == UBIREQ_Ladder)
        Owner->NotifyStatEvent(Event);
    Requests.Remove(i);
}

// Scaffolding for the link, not part of the unit.
FUbiClient *Driver_NewClient(UGameServiceSubsystem *Service)
{
    return new FUbiClient(Service);
}
FMalloc **Driver_MallocAddress()
{
    return &GMalloc;
}
