// versus_gameservice_join_match_link.cpp -- FUbiClient::JoinMatch as link context
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so the functions that join a match name this file as ltcg_context. The bodies
// follow the functions at 0x1747a0, 0x1727f0 and 0x174d00.
#include "versus_gameservice.h"
#include "versus_known_match.h"
#include "versus_lan_settings.h"
#include "versus_ubi_globals.h"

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
            unk_4b7 = 1;
            JoinLobby(Index);
            return;
        }
        Match = GMatchAfterLobby;
        unk_4b7 = 0;
    }
    Room.unk_410 = 0;
    if (unk_52c && Stats.unk_8[0] == Match && Stats.unk_8[2] == Lobby && Stats.unk_8[1] == Group) {
        Owner->MatchQueryLeaveMatch();
        Room = *Rooms.Begin();
        unk_52c = 0;
        unk_52d = 0;
        Room.unk_410 = 1;
    } else if (unk_52d && Stats.unk_38[0] == Match && Stats.unk_38[2] == Lobby && Stats.unk_38[1] == Group) {
        Owner->MatchQueryLeaveMatch();
        Room = *FriendRooms.Begin();
        Room.unk_410 = 1;
        INT InviteLobby = Invites(Stats.Invite).GroupId;
        INT InviteGroup = Invites(Stats.Invite).unk_4;
        INT InviteMatch = Invites(Stats.Invite).RoomId;
        for (INT i = 0; i < Invites.Num(); i++)
            if (Invites(i).GroupId == InviteLobby && Invites(i).unk_4 == InviteGroup
                && Invites(i).RoomId == InviteMatch)
                Invites.Remove(i--);
        unk_52c = 0;
        unk_52d = 0;
    } else {
        if (bKnown) {
            memset(&Room, 0, sizeof(Room));
            Room.unk_4 = GKnownGroup;
            Room.RoomId = GKnownLobby;
            Room.GroupId = GKnownMatch;
            Room.unk_410 = 1;
        } else {
            FRoomNode *Node = (*Lobbies)(CurrentLobby).Rooms.Begin();
            for (; Node != (*Lobbies)(CurrentLobby).Rooms.End(); Node = Node->Next)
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
    State = 1;
    for (INT Slot = 0; Slot < 3; Slot++)
        if (!QueryAddress(Slot, Index)) {
            ResetServiceQueries(this);
            break;
        }
    if (!Room.LadderGame) {
        if (!AuthorizeCDKey(0)) {
            ResetServiceQueries(this);
            Room.unk_410 = 0;
            State = 0;
            GServiceClient->StartThread();
        }
    }
}
