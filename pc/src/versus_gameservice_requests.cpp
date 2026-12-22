// versus_gameservice_requests.cpp -- the ubi.com client's list of unanswered requests
#include "versus_gameservice.h"

// Seconds the client waits for an answer
extern FLOAT GLadderRequestTimeout;
extern FLOAT GGroupRequestTimeout;

// FGameServiceClient::AddLadderRequest
void FGameServiceClient::AddLadderRequest(INT Id, TArray<FGsLadderInfo> *LadderInfos, INT Team,
                                          INT GameMode)
{
    INT Index = Requests.AddZeroed();
    Requests(Index).Type = REQUEST_Ladder;
    Requests(Index).Timeout = appSeconds() + GLadderRequestTimeout;
    Requests(Index).SetLadder(Id, LadderInfos, Team, GameMode);
}

// FGameServiceClient::AddGroupRequest
void FGameServiceClient::AddGroupRequest(INT Id, INT Kind, const TArray<INT> &Data)
{
    INT Index = Requests.AddZeroed();
    Requests(Index).Type = REQUEST_Group;
    Requests(Index).Timeout = appSeconds() + GGroupRequestTimeout;
    Requests(Index).SetGroup(Id, Kind, Data);
}

// Scaffolding for the link, not part of the unit.
void Driver_Requests(FGameServiceClient *Client, TArray<FGsLadderInfo> *Infos, TArray<INT> *Data)
{
    Client->AddLadderRequest(Data->Num(), Infos, 1, 2);
    Client->AddGroupRequest(Data->Num(), 3, *Data);
}
void Driver_RequestsAgain(FGameServiceClient *Client, TArray<FGsLadderInfo> *Infos,
                          TArray<INT> *Data)
{
    Client->AddGroupRequest(Data->Num(), 5, *Data);
    Client->AddLadderRequest(Data->Num(), Infos, 3, 4);
}
