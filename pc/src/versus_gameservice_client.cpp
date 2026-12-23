// versus_gameservice_client.cpp -- the ubi.com client's lists and their return to the start
#include "versus_gameservice.h"

// FRoomList::RemoveAll
void FRoomList::RemoveAll()
{
    FRoomNode *Node = Begin();
    while (Node != End())
        Remove(Node);
}

// FUbiClient::Reset
void FUbiClient::Reset()
{
    LoginState = 0;
    unk_159c = 0;
    memset(&AuthId, 0, sizeof(AuthId) + sizeof(OwnAddresses));
    ClearLobbies();
    Lobbies->Empty(10);
    Players.Empty(4);
    RecentPlayers.Empty(256);
    CurrentLobby = -1;
    Room.unk_410 = 0;
    Friends.Empty(10);
    Invites.Empty(10);
    BannedNames.Empty(20);
    unk_cd0 = 0;
    unk_4b8 = 0;
    State = 0;
    unk_1578 = 0;
    if (Services & CONNECTED_10) {
        UnkFunc_10b3cdb0();
        Services &= ~CONNECTED_10;
    }
    if (Services & CONNECTED_8) {
        UnkFunc_10b3cc70();
        Services &= ~CONNECTED_8;
    }
    StopAddressService();
    if (Services & CONNECTED_4) {
        UnkFunc_10b3c9c0();
        Services &= ~CONNECTED_4;
    }
    if (Services & CONNECTED_2) {
        UnkFunc_10b3caa0();
        Services &= ~CONNECTED_2;
    }
    UnkFunc_10b3c930();
}

// Scaffolding for the link, not part of the unit.
FRoomNode *Driver_Client(FUbiClient *Client, FRoomList *List,
                                     FRoomNode **Node)
{
    Client->Reset();
    List->RemoveAll();
    return List[1].Remove(*Node);
}
FRoomNode *Driver_ClientAgain(FUbiClient *Client, FRoomList *List,
                                          FRoomNode **Node)
{
    List[1].RemoveAll();
    Client->Reset();
    return List->Remove(Node[1]);
}
