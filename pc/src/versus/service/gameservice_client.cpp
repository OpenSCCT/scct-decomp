// gameservice_client.cpp -- the ubi.com client's lists and their return to the start
#include "gameservice.h"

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
    LoginState = LOGIN_None;
    LogonPurpose = LOGONFOR_Playing;
    memset(&AuthId, 0, sizeof(AuthId) + sizeof(OwnAddresses));
    ClearLobbies();
    Lobbies->Empty(10);
    Players.Empty(4);
    RecentPlayers.Empty(256);
    CurrentLobby = -1;
    Room.bValid = 0;
    Friends.Empty(10);
    Invites.Empty(10);
    BannedNames.Empty(20);
    unk_cd0 = 0;
    bRoomLeft = 0;
    State = UBISTATE_None;
    ConnectStartTime = 0;
    if (Services & SERVICE_Algorithms) {
        UnkFunc_10b3cdb0();
        Services &= ~SERVICE_Algorithms;
    }
    if (Services & SERVICE_Ladders) {
        UnkFunc_10b3cc70();
        Services &= ~SERVICE_Ladders;
    }
    StopAddressService();
    if (Services & SERVICE_Friends) {
        UnkFunc_10b3c9c0();
        Services &= ~SERVICE_Friends;
    }
    if (Services & SERVICE_Lobbies) {
        UnkFunc_10b3caa0();
        Services &= ~SERVICE_Lobbies;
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
