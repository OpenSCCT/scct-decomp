// ubi_client_rooms.cpp -- the ubi.com client in rooms and lobbies
//
// Class, method and constant names are ours.
#include "../ubi/ubi_arrays.h"
#include "ubi_client_events.h"
#include "gameservice_subsystem.h"

#define GAME_VERSION 167

// The CD key library: takes a player's key from the players of a server.
void __stdcall UbiCdKeyDisconnect(void *Client, void *Game, const FAuthId *AuthId);

void StartServerReport(FUbiClient *Client);

// FUbiClient::OnJoinLobby
void FUbiClient::OnJoinLobby(BYTE Result, INT Reason, const ANSICHAR *Name, INT GroupId,
    INT LobbyId)
{
    if (WantedLobby == -1)
        return;
    if (Result == UBI_RESULT_Ok) {
        CurrentLobby = FindLobby(LobbyId, GroupId);
        FUbiLobby *Lobby = &(*Lobbies)(CurrentLobby);
        Pinger.RemoveAllRooms();
        Lobby->Rooms.RemoveAll();
        if (State == UBISTATE_Creating) {
            CreateRoom();
            StartServerReport(this);
        } else {
            Owner->NotifyOnLineEvent(EVTGS_LOBBY_JOINED);
            if (bJoinMatchAfterLobby)
                JoinMatch(-1, -1, -1, 1);
        }
    } else if (Reason == 12) {
        CurrentLobby = WantedLobby;
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_JOINED);
    } else {
        ResetAddressQueries();
        Room.bValid = 0;
        JoinFailed(Reason);
        State = UBISTATE_None;
        Owner->NotifyOnLineEvent(EVTGS_LOBBY_UNACCESSIBLE);
        CurrentLobby = -1;
    }
    WantedLobby = -1;
}

// FUbiClient::OnPlayerLeft: someone left the player's own room, or a lobby.
void FUbiClient::OnPlayerLeft(const ANSICHAR *Name, INT RoomId, INT LobbyId)
{
    INT Lobby;
    if (Room.bValid && Room.RoomId == RoomId && Room.LobbyId == LobbyId) {
        Lobby = FindLobby(LobbyId, Room.GroupId);
        if (Lobby != -1) {
            (*Lobbies)(Lobby).NumPlayers--;
            bListChanged[UBILIST_Lobbies] = 1;
        }
        for (INT i = 0; i < Players.Num(); i++) {
            if (appStricmp(Players(i).Name, appFromAnsi(Name, 0)) == 0) {
                if (State == UBISTATE_Hosting) {
                    if (Players(i).AuthState == 2)
                        UbiCdKeyDisconnect(CDKeyClient, &CDKeyServer, &Players(i).AuthId);
                    Owner->UpdateMatch();
                }
                Players.Remove(i);
                ConfirmPlayers();
                break;
            }
        }
    } else {
        Lobby = FindLobby(LobbyId, RoomId);
        if (Lobby != -1) {
            (*Lobbies)(Lobby).NumPlayers--;
            bListChanged[UBILIST_Lobbies] = 1;
        }
    }
}

// FUbiClient::OnCreateRoom
void FUbiClient::OnCreateRoom(BYTE Result, INT Reason, const ANSICHAR *Name, INT RoomId,
    INT LobbyId)
{
    ANSICHAR Version[0x21];
    if (Result == UBI_RESULT_Ok) {
        State = UBISTATE_Hosting;
        CreatedRoomId = RoomId;
        CreatedLobbyId = LobbyId;
        _itoa(GAME_VERSION, Version, 10);
        SendJoinRoom(RoomId, LobbyId, GamePassword, 0, Version, 0x80);
    } else {
        ResetAddressQueries();
        Room.bValid = 0;
        JoinFailed(Reason);
        State = UBISTATE_None;
    }
}

// FUbiClient::OnMatchResults: every player's part of a finished match.
void FUbiClient::OnMatchResults(INT Query, BYTE Result, INT Error, LobbyNumberList *Results,
    INT Count)
{
    INT i;
    for (i = Requests.Num() - 1; i >= 0; i--) {
        if (Requests(i).Type == UBIREQ_CreateRoom && Requests(i).Room.Query == Query)
            break;
    }
    if (i < 0)
        return;
    if (!Room.LadderGame) {
        Requests.Remove(i);
        return;
    }
    if (Result == UBI_RESULT_Ok) {
        Scores.AddZeroed(Count);
        BYTE bFound = 0;
        for (INT Player = 0; Player < Count; Player++) {
            const FUbiMatchResult *PlayerResult =
                (const FUbiMatchResult *)Results[Player].Numbers;
            if (appStricmp(appFromAnsi(Results[Player].Name, 0),
                           *Owner->Accounts(Owner->CurrentAccount).Name) == 0) {
                bFound = 1;
                AddMatchResult(0, PlayerResult);
                UpdateHostStanding();
            }
            appStrncpy(Scores(Player).Name, appFromAnsi(Results[Player].Name, 0), 0x10);
            Scores(Player).Score = PlayerResult->Score;
            Scores(Player).Level = PlayerResult->Level;
            if (PlayerResult->bSpy)
                Scores(Player).bMercenary = 0;
            else
                Scores(Player).bMercenary = 1;
        }
        if (!bFound)
            RequestStandings(0, 0);
        Owner->NotifyMatchEvent(EVTGS_MATCH_RESULT_RECEIVED);
    } else {
        RequestStandings(0, 0);
        Owner->NotifyMatchEvent(EVTGS_MATCH_RESULT_UNAVAILABLE);
    }
    Requests.Remove(i);
}

// Scaffolding for the link, not part of the unit.
FUbiClient *Driver_NewClient(UGameServiceSubsystem *Service)
{
    return new FUbiClient(Service);
}
FMalloc **Driver_MallocAddress()
{
    return &GMalloc;
}
