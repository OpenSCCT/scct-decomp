// ubi_client_standings_answered.cpp -- the service answers a query of a ladder
//
// Class, method and constant names are ours.

#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "ubi_ladder.h"
#include "gameservice_subsystem.h"
#include "../build.h"
#include "ubi_client.h"

// FUbiClient::OnAnswer
void FUbiClient::OnAnswer(BYTE Result, INT Reason, INT Query)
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

// FLadderRows::Empty is TArray<FLadderRow>::Empty; its body follows the unit in
// service/ubi_client_tick_requests.cpp. noinline stands for the callers this link does not have,
// and FPlainArray::Empty for FArray::Empty, whose body retail's callers do not know. Never a unit
// of
// its own.

// The link reads the functions below as context. Other sources record them.

class FPlainArray {
public:
    void Empty(INT ElementSize, INT Slack);
};

// FLadderRows::Empty
__declspec(noinline) void FLadderRows::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FLadderRow();
    ((FPlainArray *)this)->Empty(sizeof(FLadderRow), Slack);
}
