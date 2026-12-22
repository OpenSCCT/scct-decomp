// versus_gameservice_join_match_link.cpp -- FGameServiceClient::JoinMatch as link context
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so the functions that join a match name this file as ltcg_context. The bodies
// follow the functions at 0x1747a0, 0x1727f0 and 0x174d00.
#include "versus_gameservice.h"

extern INT GMatchAfterLobby;                     // 0x10d519f0

// FGameServiceClient::FindLobbyEntry (0x1747a0)
INT FGameServiceClient::FindLobbyEntry(INT LobbyId, INT GroupId)
{
    for (INT i = 0; i < Lobbies->Num(); i++) {
        if ((*Lobbies)(i).unk_4 == GroupId && (*Lobbies)(i).unk_8 == LobbyId)
            return i;
    }
    return -1;
}

// FGameServiceClient::JoinLobby (0x1727f0)
void FGameServiceClient::JoinLobby(INT Lobby)
{
    unk_838 = Lobby;
    if (unk_834 != -1) {
        CurrentLobby = unk_834;
        unk_834 = -1;
    }
    if (CurrentLobby != -1)
        UnkFunc_10b3cb00(GetLobbyGroup(), GetLobbyId());
    else if (Lobby != -1)
        UnkFunc_10b3cb10((*Lobbies)(Lobby).unk_4, (*Lobbies)(Lobby).unk_8, 0x140);
}

extern "C" int __stdcall Resolve(const ANSICHAR *Host);
extern "C" _WORD __stdcall SwapPort(INT Port);
extern INT GKnownMatch;                          // 0x10cbca48
extern INT GKnownLobby;                          // 0x10cbca4c
extern INT GKnownGroup;                          // 0x10cbca50
extern INT GServerPort;                          // 0x10cbca54
extern FString GServerAddress;                   // 0x10cbca5c
extern FGameServiceClient *GServiceClient;       // 0x10c92248

// Retail passes these three by address to the code that parses a match's description, so a store
// through a pointer may change them.
INT *GKnownLinkAddresses[3] = { &GKnownMatch, &GKnownLobby, &GKnownGroup };

BYTE OpenServiceConnection(FGameServiceClient *Client, const TCHAR *Address, _WORD Port);
void ResetServiceQueries(FGameServiceClient *Client);

// FGameServiceClient::JoinMatch
void FGameServiceClient::JoinMatch(INT Group, INT Lobby, INT Match, INT bKnown)
{
    INT Index = FindLobbyEntry(Lobby, Group);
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
    unk_c4c = 0;
    if (unk_52c && unk_4c4 == Match && unk_4cc == Lobby && unk_4c8 == Group) {
        Owner->LeaveMatch();
        Rooms.Current = Rooms.Used->Next;
        *(FGameServiceMatch *)&unk_83c = *Rooms.Current;
        unk_52c = 0;
        unk_52d = 0;
        unk_c4c = 1;
    } else if (unk_52d && unk_4f4 == Match && unk_4fc == Lobby && unk_4f8 == Group) {
        Owner->LeaveMatch();
        FriendRooms.Current = FriendRooms.Used->Next;
        *(FGameServiceMatch *)&unk_83c = *FriendRooms.Current;
        unk_c4c = 1;
        INT InviteLobby = Invites(unk_500).unk_8;
        INT InviteGroup = Invites(unk_500).unk_4;
        INT InviteMatch = Invites(unk_500).unk_0;
        for (INT i = 0; i < Invites.Num(); i++)
            if (Invites(i).unk_8 == InviteLobby && Invites(i).unk_4 == InviteGroup
                && Invites(i).unk_0 == InviteMatch)
                Invites.Remove(i--);
        unk_52c = 0;
        unk_52d = 0;
    } else {
        if (bKnown) {
            memset(&unk_83c, 0, sizeof(FGameServiceMatch));
            unk_840 = GKnownGroup;
            unk_844 = GKnownLobby;
            unk_83c = GKnownMatch;
            unk_c4c = 1;
        } else {
            FGameServiceMatchNode *Node = (*Lobbies)(CurrentLobby).Matches.Begin();
            (*Lobbies)(CurrentLobby).Matches.Current = Node;
            for (; Node != (*Lobbies)(CurrentLobby).Matches.End(); Node = Node->Next)
                if (Node->unk_0 == Match) {
                    *(FGameServiceMatch *)&unk_83c = *Node;
                    unk_c4c = 1;
                    break;
                }
        }
    }
    if (!unk_c4c) {
        Owner->NotifyMatchEvent(0x18);
        return;
    }
    if (unk_730)
        unk_730 = 0;
    const TCHAR *Address;
    if (bKnown) {
        strcpy(ServerAddress, appToAnsi(*GServerAddress, 0));
        *(INT *)(ServerAddress + 0x10) = Resolve(appToAnsi(*GServerAddress, 0));
        ServerPort = SwapPort((_WORD)GServerPort);
        if (!ServerAddress[0])
            strcpy(ServerAddress, appToAnsi(UserName, 0));
        Address = appFromAnsi(ServerAddress, 0);
    } else {
        if (!ServerAddress[0])
            strcpy(ServerAddress, appToAnsi(UserName, 0));
        Address = appFromAnsi(ServerAddress, 0);
    }
    OpenServiceConnection(this, Address, SwapPort(ServerPort));
    unk_157c = 1;
    for (INT Slot = 0; Slot < 3; Slot++)
        if (!QueryAddress(Slot, Index)) {
            ResetServiceQueries(this);
            break;
        }
    if (!unk_85c) {
        if (!AuthorizeCDKey(0)) {
            ResetServiceQueries(this);
            unk_c4c = 0;
            unk_157c = 0;
            GServiceClient->UnkFunc_10a72ec0();
        }
    }
}
