// versus_ubi_client_standings_answered.cpp -- the service answers a query of a ladder
//
// Class, method and constant names are ours. The events are numbered: nothing names them.
#include "versus_ubi_client_events.h"
#include "versus_ubi_ladder.h"

// TArray::Remove: the requests can own memory. The unit is in versus_ubi_client_tick_requests.cpp.
template<> void TArray<FUbiRequest>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~FUbiRequest();
    FArray::Remove(Index, Count, sizeof(FUbiRequest));
}

// FUbiClient::StandingsAnswered
void FUbiClient::StandingsAnswered(BYTE Result, INT Reason, INT Query)
{
    INT i;
    for (i = Requests.Num() - 1; i >= 0; i--) {
        if (Requests(i).Type == UBIREQ_Ladder && Requests(i).unk_c == Query)
            break;
        if (Requests(i).Type == UBIREQ_Standings && Requests(i).unk_c == Query)
            break;
    }
    if (i < 0) {
        if (Result == UBI_RESULT_Ok)
            UnkFunc_10b3cd90(Query);
        return;
    }
    INT Event;
    if (Result == UBI_RESULT_Ok) {
        INT Size;
        INT Count;
        UnkFunc_10b3cd30(Query, &Size);
        UnkFunc_10b3cd40(Query, &Count);
        if (Requests(i).Type == UBIREQ_Ladder) {
            LadderSizes[Requests(i).Ladder.Ladder] = Size;
            Requests(i).Ladder.Rows->Empty(Count);
        } else {
            Standings[Requests(i).Standing.Ladder].unk_18 = Size;
        }
        if (Count) {
            UnkFunc_10b3cd50(Query, 0);
            if (Requests(i).Type == UBIREQ_Ladder) {
                Requests(i).Ladder.Rows->AddZeroed(Count);
                for (DWORD Row = 0; Row < (DWORD)Count; Row++) {
                    ReadLadderRow(&Requests(i).Ladder, Row);
                    UnkFunc_10b3cd60(Query);
                }
            } else {
                ReadStanding(&Requests(i).Standing);
                UpdateHostStanding();
            }
            Event = 0xaa;
        } else {
            Event = 0xab;
        }
        UnkFunc_10b3cd90(Query);
    } else {
        if (Requests(i).Type == UBIREQ_Ladder)
            Requests(i).Ladder.Rows->Empty();
        Event = 0xa9;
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
