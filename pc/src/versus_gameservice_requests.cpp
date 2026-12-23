// versus_gameservice_requests.cpp -- the ubi.com client's list of unanswered requests
#include "versus_gameservice.h"
#include "versus_ubi_globals.h"

// Seconds the client waits for an answer

// FUbiClient::AddLadderRequest
void FUbiClient::AddLadderRequest(INT Id, TArray<FGsLadderInfo> *LadderInfos, INT Team,
                                          INT GameMode)
{
    INT Index = Requests.AddZeroed();
    Requests(Index).Type = UBIREQ_Ladder;
    Requests(Index).Timeout = appSeconds() + GLadderRequestTimeout;
    Requests(Index).SetLadder(Id, LadderInfos, Team, GameMode);
}

// FUbiClient::AddGroupRequest
void FUbiClient::AddGroupRequest(INT Id, INT Kind, const TArray<INT> &Data)
{
    INT Index = Requests.AddZeroed();
    Requests(Index).Type = UBIREQ_Group;
    Requests(Index).Timeout = appSeconds() + GGroupRequestTimeout;
    Requests(Index).SetGroup(Id, Kind, Data);
}

// Scaffolding for the link, not part of the unit.
void Driver_Requests(FUbiClient *Client, TArray<FGsLadderInfo> *Infos, TArray<INT> *Data)
{
    Client->AddLadderRequest(Data->Num(), Infos, 1, 2);
    Client->AddGroupRequest(Data->Num(), 3, *Data);
}
void Driver_RequestsAgain(FUbiClient *Client, TArray<FGsLadderInfo> *Infos,
                          TArray<INT> *Data)
{
    Client->AddGroupRequest(Data->Num(), 5, *Data);
    Client->AddLadderRequest(Data->Num(), Infos, 3, 4);
}
