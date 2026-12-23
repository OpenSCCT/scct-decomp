// ubi_client_join_match.cpp -- the ubi.com client joins the host of a match
//
// Class, method and member names are ours; those of the known match follow
// service/gameservice_join_match_link.cpp.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "ubi_client_addresses.h"
#include "../object/known_match.h"
#include "../game/lan/lan_settings.h"
#include "../ubi/ubi_globals.h"
#include "gameservice_subsystem.h"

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
            bJoinMatchAfterLobby = 1;
            JoinLobby(Index);
            return;
        }
        bJoinMatchAfterLobby = 0;
        Match = GMatchAfterLobby;
    }
    Room.bValid = 0;
    INT i;
    if (bJoinFriend && Stats.FriendRoom.Room == Match && Stats.FriendRoom.Lobby == Lobby
        && Stats.FriendRoom.Group == Group) {
        Owner->MatchQueryLeaveMatch();
        Room = *Rooms.Begin();
        bJoinFriend = 0;
        bJoinInvite = 0;
        Room.bValid = 1;
    } else if (bJoinInvite && Stats.InviteRoom.Room == Match && Stats.InviteRoom.Lobby == Lobby
               && Stats.InviteRoom.Group == Group) {
        Owner->MatchQueryLeaveMatch();
        Room = *FriendRooms.Begin();
        Room.bValid = 1;
        INT InviteRoom = Invites(Stats.Invite).RoomId;
        INT InviteGroup = Invites(Stats.Invite).GroupId;
        INT InviteLobby = Invites(Stats.Invite).LobbyId;
        for (i = 0; i < Invites.Num(); i++) {
            if (Invites(i).RoomId == InviteRoom && Invites(i).GroupId == InviteGroup
                && Invites(i).LobbyId == InviteLobby)
                Invites.Remove(i--);
        }
        bJoinFriend = 0;
        bJoinInvite = 0;
    } else if (bKnown) {
        memset(&Room, 0, sizeof(Room));
        Room.GroupId = GKnownGroup;
        Room.LobbyId = GKnownLobby;
        Room.RoomId = GKnownMatch;
        Room.bValid = 1;
    } else {
        for (FRoomNode *Node = (*Lobbies)(Index).Rooms.Begin();
             Node != (*Lobbies)(Index).Rooms.End(); Node = Node->Next) {
            if (Node->RoomId == Match) {
                Room = *Node;
                Room.bValid = 1;
                break;
            }
        }
    }
    if (!Room.bValid) {
        Owner->NotifyMatchEvent(EVTLIVE_MATCH_INVALID_MATCH);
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
    for (i = 0; i < 4; i++)
        QueryHandles[i] = 0xff;
    State = UBISTATE_Joining;
    for (i = 0; i < 3; i++) {
        if (!QueryAddress(i, Index)) {
            ResetAddressQueries();
            break;
        }
    }
    if (!NumQueries) {
        if (!AuthorizeCDKey(0)) {
            ResetAddressQueries();
            Room.bValid = 0;
            State = UBISTATE_None;
            GUbiClient->NotifyOnLineEvent(EVTGS_CDKEY_ERROR_AUTH_GENERROR);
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
