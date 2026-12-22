// versus_ubi_client_join_match.cpp -- the ubi.com client joins the host of a match
//
// Class, method and member names are ours; those of the known match follow
// versus_gameservice_join_match_link.cpp.
#include "versus_ubi_client_events.h"
#include "versus_ubi_client_addresses.h"

extern INT GMatchAfterLobby;
extern INT GKnownMatch;                    // these three: the match the player was told of
extern INT GKnownLobby;
extern INT GKnownGroup;
extern INT GServerPort;
extern FString GServerAddress;
extern FUbiClient *GUbiClient;

// FUbiClient::JoinMatch
void FUbiClient::JoinMatch(INT Group, INT Lobby, INT Match, INT bKnown)
{
    INT Index = FindLobby(Lobby, Group);
    if (Index == -1 && !bKnown)
        return;
    if (Index == -1 || bKnown) {
        INT OldGroup = GetLobbyGroup();
        INT OldLobby = GetLobbyId();
        if ((OldGroup != Group || OldLobby != Lobby) && Lobby != -1 && Group != -1) {
            GMatchAfterLobby = Match;
            unk_4b7 = 1;
            JoinLobby(Index);
            return;
        }
        unk_4b7 = 0;
        Match = GMatchAfterLobby;
    }
    Room.unk_410 = 0;
    INT i;
    if (unk_52c && Stats.unk_8[0] == Match && Stats.unk_8[2] == Lobby && Stats.unk_8[1] == Group) {
        Owner->VirtualSlot84();
        Room = *Rooms.Begin();
        unk_52c = 0;
        unk_52d = 0;
        Room.unk_410 = 1;
    } else if (unk_52d && Stats.unk_38[0] == Match && Stats.unk_38[2] == Lobby
               && Stats.unk_38[1] == Group) {
        Owner->VirtualSlot84();
        Room = *FriendRooms.Begin();
        Room.unk_410 = 1;
        INT InviteGroup = Invites(Stats.Invite).GroupId;
        INT InviteLobby = Invites(Stats.Invite).unk_4;
        INT InviteMatch = Invites(Stats.Invite).RoomId;
        for (i = 0; i < Invites.Num(); i++) {
            if (Invites(i).GroupId == InviteGroup && Invites(i).unk_4 == InviteLobby
                && Invites(i).RoomId == InviteMatch)
                Invites.Remove(i--);
        }
        unk_52c = 0;
        unk_52d = 0;
    } else if (bKnown) {
        memset(&Room, 0, sizeof(Room));
        Room.unk_4 = GKnownGroup;
        Room.RoomId = GKnownLobby;
        Room.GroupId = GKnownMatch;
        Room.unk_410 = 1;
    } else {
        for (FRoomNode *Node = (*Lobbies)(Index).Rooms.Begin();
             Node != (*Lobbies)(Index).Rooms.End(); Node = Node->Next) {
            if (Node->GroupId == Match) {
                Room = *Node;
                Room.unk_410 = 1;
                break;
            }
        }
    }
    if (!Room.unk_410) {
        Owner->NotifyMatchEvent(0x18);
        return;
    }
    if (AddressDriver)
        AddressDriver = 0;
    if (bKnown) {
        strcpy(Room.HostAddress.Text, appToAnsi(*GServerAddress, 0));
        Room.HostAddress.Address = inet_addr(appToAnsi(*GServerAddress, 0));
        Room.HostAddress.Port = htons((_WORD)GServerPort);
        if (!Room.HostAddress.Text[0])
            strcpy(Room.HostAddress.Text, appToAnsi(Room.AddressText, 0));
        OpenConnection(appFromAnsi(Room.HostAddress.Text, 0), ntohs(Room.HostAddress.Port));
    } else {
        if (!Room.HostAddress.Text[0])
            strcpy(Room.HostAddress.Text, appToAnsi(Room.AddressText, 0));
        OpenConnection(appFromAnsi(Room.HostAddress.Text, 0), ntohs(Room.HostAddress.Port));
    }
    strncpy(JoinAddress.Text, Room.HostAddress.Text, sizeof(JoinAddress.Text));
    JoinAddress.Port = ntohs(Room.HostAddress.Port);
    INT *AllHandles = (INT *)QueryHandles;
    *AllHandles = -1;
    State = 1;
    for (i = 0; i < 3; i++) {
        if (!QueryAddress(i, Index)) {
            ResetAddressQueries();
            break;
        }
    }
    if (!NumQueries) {
        if (!AuthorizeCDKey(0)) {
            ResetAddressQueries();
            Room.unk_410 = 0;
            State = 0;
            GUbiClient->NotifyOnLineEvent(0x9f);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_JoinMatch(FUbiClient *Client, INT *Values)
{
    Client[0].JoinMatch(Values[0], Values[1], Values[2], Values[3]);
    Client[1].JoinMatch(Values[4], Values[5], Values[6], Values[7]);
}
void Driver_KnownMatch(INT **Addresses)
{
    Addresses[0] = &GKnownMatch;
    Addresses[1] = &GKnownLobby;
    Addresses[2] = &GKnownGroup;
    Addresses[3] = &GServerPort;
}
