// gameservice_join_match_link.cpp -- FUbiClient::JoinMatch as link context
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so the functions that join a match name this file as ltcg_context. The bodies
// follow the functions at 0x1747a0, 0x1727f0 and 0x174d00.
#include "gameservice.h"
#include "../object/known_match.h"
#include "../game/lan/lan_settings.h"
#include "../ubi/ubi_globals.h"

// FUbiClient::FindLobby (0x1747a0)
INT FUbiClient::FindLobby(INT LobbyId, INT GroupId)
{
    for (INT i = 0; i < Lobbies->Num(); i++) {
        if ((*Lobbies)(i).GroupId == GroupId && (*Lobbies)(i).LobbyId == LobbyId)
            return i;
    }
    return -1;
}

// FUbiClient::JoinLobby (0x1727f0)
void FUbiClient::JoinLobby(INT Lobby)
{
    WantedLobby = Lobby;
    if (PreviousLobby != -1) {
        CurrentLobby = PreviousLobby;
        PreviousLobby = -1;
    }
    if (CurrentLobby != -1)
        UnkFunc_10b3cb00(GetLobbyGroup(), GetLobbyId());
    else if (Lobby != -1)
        UnkFunc_10b3cb10((*Lobbies)(Lobby).GroupId, (*Lobbies)(Lobby).LobbyId, 0x140);
}

extern "C" int __stdcall Resolve(const ANSICHAR *Host);
extern "C" _WORD __stdcall SwapPort(INT Port);
extern FUbiClient *GServiceClient;       // 0x10c92248

// Retail passes these three by address to the code that parses a match's description, so a store
// through a pointer may change them.
INT *GKnownLinkAddresses[3] = { &GKnownMatch, &GKnownLobby, &GKnownGroup };

BYTE OpenServiceConnection(FUbiClient *Client, const TCHAR *Address, _WORD Port);
void ResetServiceQueries(FUbiClient *Client);

// FUbiClient::JoinMatch
void FUbiClient::JoinMatch(INT Group, INT Lobby, INT Match, INT bKnown)
{
    INT Index = FindLobby(Lobby, Group);
    if (Index == -1 && !bKnown)
        return;
    if (Index == -1 || bKnown) {
        if ((GetLobbyGroup() != Group || GetLobbyId() != Lobby) && Lobby != -1 && Group != -1) {
            GMatchAfterLobby = Match;
            bJoinMatchAfterLobby = 1;
            JoinLobby(Index);
            return;
        }
        Match = GMatchAfterLobby;
        bJoinMatchAfterLobby = 0;
    }
    Room.bValid = 0;
    if (bJoinFriend && Stats.FriendRoom.Room == Match && Stats.FriendRoom.Lobby == Lobby
        && Stats.FriendRoom.Group == Group) {
        Owner->MatchQueryLeaveMatch();
        Room = *Rooms.Begin();
        bJoinFriend = 0;
        bJoinInvite = 0;
        Room.bValid = 1;
    } else if (bJoinInvite && Stats.InviteRoom.Room == Match
        && Stats.InviteRoom.Lobby == Lobby && Stats.InviteRoom.Group == Group) {
        Owner->MatchQueryLeaveMatch();
        Room = *FriendRooms.Begin();
        Room.bValid = 1;
        INT InviteRoom = Invites(Stats.Invite).RoomId;
        INT InviteGroup = Invites(Stats.Invite).GroupId;
        INT InviteLobby = Invites(Stats.Invite).LobbyId;
        for (INT i = 0; i < Invites.Num(); i++)
            if (Invites(i).RoomId == InviteRoom && Invites(i).GroupId == InviteGroup
                && Invites(i).LobbyId == InviteLobby)
                Invites.Remove(i--);
        bJoinFriend = 0;
        bJoinInvite = 0;
    } else {
        if (bKnown) {
            memset(&Room, 0, sizeof(Room));
            Room.GroupId = GKnownGroup;
            Room.LobbyId = GKnownLobby;
            Room.RoomId = GKnownMatch;
            Room.bValid = 1;
        } else {
            FRoomNode *Node = (*Lobbies)(CurrentLobby).Rooms.Begin();
            for (; Node != (*Lobbies)(CurrentLobby).Rooms.End(); Node = Node->Next)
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
    const TCHAR *Address;
    if (bKnown) {
        strcpy(Room.HostAddress.Text, appToAnsi(*GServerAddress, 0));
        Room.HostAddress.Address = Resolve(appToAnsi(*GServerAddress, 0));
        Room.HostAddress.Port = SwapPort((_WORD)GServerPort);
        if (!Room.HostAddress.Text[0])
            strcpy(Room.HostAddress.Text, appToAnsi(Room.AddressText, 0));
        Address = appFromAnsi(Room.HostAddress.Text, 0);
    } else {
        if (!Room.HostAddress.Text[0])
            strcpy(Room.HostAddress.Text, appToAnsi(Room.AddressText, 0));
        Address = appFromAnsi(Room.HostAddress.Text, 0);
    }
    OpenServiceConnection(this, Address, SwapPort(Room.HostAddress.Port));
    State = UBISTATE_Joining;
    for (INT Slot = 0; Slot < 3; Slot++)
        if (!QueryAddress(Slot, Index)) {
            ResetServiceQueries(this);
            break;
        }
    if (!Room.LadderGame) {
        if (!AuthorizeCDKey(0)) {
            ResetServiceQueries(this);
            Room.bValid = 0;
            State = UBISTATE_None;
            GServiceClient->StartThread();
        }
    }
}
