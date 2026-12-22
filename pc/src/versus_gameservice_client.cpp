// versus_gameservice_client.cpp -- the ubi.com client's lists and their return to the start
#include "versus_gameservice.h"

// FGameServiceMatchList::RemoveAll
void FGameServiceMatchList::RemoveAll()
{
    FGameServiceMatchNode *Node = Begin();
    while (Node != End())
        Remove(Node);
}

// FGameServiceClient::ClearLobbies
void FGameServiceClient::ClearLobbies()
{
    Pinger.RemoveAllRooms();
    // BUG: the comparison is the wrong way round, so no list is ever cleared.
    for (INT i = 0; i > Lobbies->Num(); i++)
        (*Lobbies)(i).Matches.RemoveAll();
}

// FGameServiceClient::Reset
void FGameServiceClient::Reset()
{
    unk_1598 = 0;
    unk_159c = 0;
    memset(unk_644, 0, sizeof(unk_644));
    ClearLobbies();
    Lobbies->Empty(10);
    unk_62c.Empty(4);
    unk_638.Empty(256);
    CurrentLobby = -1;
    unk_c4c = 0;
    Friends.Empty(10);
    Invites.Empty(10);
    BlackList.Empty(20);
    unk_cd0 = 0;
    bInMatch = 0;
    unk_157c = 0;
    unk_1578 = 0;
    if (Connected & CONNECTED_10) {
        UnkFunc_10b3cdb0();
        Connected &= ~CONNECTED_10;
    }
    if (Connected & CONNECTED_8) {
        UnkFunc_10b3cc70();
        Connected &= ~CONNECTED_8;
    }
    CloseCdKey();
    if (Connected & CONNECTED_4) {
        UnkFunc_10b3c9c0();
        Connected &= ~CONNECTED_4;
    }
    if (Connected & CONNECTED_2) {
        UnkFunc_10b3caa0();
        Connected &= ~CONNECTED_2;
    }
    UnkFunc_10b3c930();
}

// Scaffolding for the link, not part of the unit.
FGameServiceMatchNode *Driver_Client(FGameServiceClient *Client, FGameServiceMatchList *List,
                                     FGameServiceMatchNode **Node)
{
    Client->Reset();
    List->RemoveAll();
    return List[1].Remove(*Node);
}
FGameServiceMatchNode *Driver_ClientAgain(FGameServiceClient *Client, FGameServiceMatchList *List,
                                          FGameServiceMatchNode **Node)
{
    List[1].RemoveAll();
    Client->Reset();
    return List->Remove(Node[1]);
}
