// ubi_client_lobbies.cpp -- how the ubi.com client enters and leaves lobbies and rooms
//
// Class and method names are ours.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"

#define GAME_VERSION 167

// FUbiClient::JoinLobbyToHost: enters a lobby to open a room in it.
void FUbiClient::JoinLobbyToHost(INT Lobby)
{
    State = UBISTATE_Creating;
    JoinLobby(Lobby);
}

// FUbiClient::JoinLobby: leaves the lobby the player is in; asks for the wanted one when in none.
void FUbiClient::JoinLobby(INT Lobby)
{
    FUbiLobby *Wanted = &(*Lobbies)(Lobby);
    WantedLobby = Lobby;
    if (PreviousLobby != -1) {
        CurrentLobby = PreviousLobby;
        PreviousLobby = -1;
    }
    if (CurrentLobby != -1)
        SendLeaveGroup(GetLobbyGroup(), GetLobbyId());
    else if (Lobby != -1)
        SendJoinLobby(Wanted->GroupId, Wanted->LobbyId, "", 0x140);
}

// FUbiClient::LeaveRoom
void FUbiClient::LeaveRoom()
{
    bRoomLeft = 1;
    SendLeaveGroup(Room.RoomId, Room.LobbyId);
    bRefillLobbies = 1;
    PreviousLobby = CurrentLobby;
    SendLobbyRequest6d(UBI_GAME_NAME);
}

// FUbiClient::CreateRoom: opens a room in the lobby the player is in.
void FUbiClient::CreateRoom()
{
    ANSICHAR Version[0x21];
    MatchInfo.bPunkBuster = 0;
    _itoa(GAME_VERSION, Version, 10);
    SendCreateRoom(GetLobbyGroup(), GetLobbyId(), RoomName, UBI_GAME_NAME, 5, MaxPlayers,
        MaxVisitors, (const ANSICHAR *)&MatchInfo, sizeof(MatchInfo), 0, 0, GamePassword, "1.0", Version);
}

// FUbiClient::FindLobby: the place in the list of the lobby with these two numbers, or -1.
INT FUbiClient::FindLobby(INT LobbyId, INT GroupId)
{
    for (INT i = 0; i < Lobbies->Num(); i++) {
        if ((*Lobbies)(i).GroupId == GroupId && (*Lobbies)(i).LobbyId == LobbyId)
            return i;
    }
    return -1;
}

// FUbiClient::JoinRoom
void FUbiClient::JoinRoom()
{
    ANSICHAR Version[0x21];
    SendAddresses();
    _itoa(GAME_VERSION, Version, 10);
    SendJoinRoom(Room.RoomId, Room.LobbyId, GamePassword, 0, Version, 0x80);
}

// FUbiClient::SendAddresses: tells the service the player's identity and addresses.
void FUbiClient::SendAddresses()
{
    appMemcpy(OwnAddresses, QueriedAddresses, sizeof(OwnAddresses));
    SendChangePlayerInfo(&AuthId, sizeof(AuthId) + sizeof(OwnAddresses));
}

// Scaffolding for the link, not part of the unit.
void Driver_Lobbies(FUbiClient *Client, INT *Values)
{
    Client[0].JoinLobbyToHost(Values[0]);
    Client[1].JoinLobbyToHost(Values[1]);
    Client[0].JoinLobby(Values[0]);
    Client[1].JoinLobby(Values[1]);
    Client[0].LeaveRoom();
    Client[1].LeaveRoom();
    Client[0].CreateRoom();
    Client[1].CreateRoom();
    Client[0].JoinRoom();
    Client[1].JoinRoom();
    Values[0] = Client[0].FindLobby(Values[1], Values[2]);
    Values[0] = Client[1].FindLobby(Values[3], Values[4]);
}
