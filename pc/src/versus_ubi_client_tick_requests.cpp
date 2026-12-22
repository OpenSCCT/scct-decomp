// versus_ubi_client_tick_requests.cpp -- the queries of the ubi.com client that were not answered
//
// Class, method and constant names are ours.
#include "versus_build.h"
#include "versus_ubi_client.h"

// Seconds until a request of each type is sent again.
extern FLOAT GRequestRetryDelays[UBIREQ_Max];

// A row of the shown ladder.
struct FLadderRow {
    FString Name;
    BYTE unk_c[0x6c - 0xc];
};

// TArray::Remove: the requests can own memory.
template<> void TArray<FUbiRequest>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~FUbiRequest();
    FArray::Remove(Index, Count, sizeof(FUbiRequest));
}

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
                Owner->NotifyMatchEvent(0x18);
                break;
            case UBIREQ_Ladder:
                ((TArray<FLadderRow> *)Request.unk_8)->Empty();
                Owner->NotifyStatEvent(0xa9);
                break;
            case UBIREQ_Standings:
                RequestStandings(Request.unk_14, Request.unk_8);
                break;
            case UBIREQ_CreateRoom:
                RequestStandings(0, 0);
                Owner->NotifyMatchEvent(0xa8);
                break;
            case UBIREQ_CreateRoomAnswer:
                UnkFunc_10b3cb30(Room.GroupId, GetLobbyId());
                break;
            case UBIREQ_JoinRoom:
                if ((BYTE)Request.unk_10)
                    Owner->NotifyMatchEvent(0x14);
                else
                    Owner->NotifyMatchEvent(0x18);
                break;
            case UBIREQ_Group:
                if (Request.unk_c == 4) {
                    Owner->NotifyLogonEvent(1);
                } else if (Request.unk_10 < 3) {
                    INT Query = Owner->SendGroup((const INT *)Request.unk_14, Request.unk_18, Request.unk_c);
                    if (Request.unk_8 == Owner->unk_94)
                        Owner->unk_94 = Query;
                    if (Query) {
                        Request.unk_8 = Query;
                        Request.unk_10++;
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
    Rows[1].Empty();
}
