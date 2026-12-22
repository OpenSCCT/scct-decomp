// versus_ubi_client_room_events.cpp -- the ubi.com client in rooms and lobbies
//
// Class, method and constant names are ours. The events are numbered: nothing names them.
#include "versus_ubi_client_events.h"

#define GAME_VERSION 167

// The CD key library: takes a player's key from the players of a server.
void __stdcall UnkFunc_10b357c0(void *Client, void *Game, const FAuthId *AuthId);

void UnkFunc_10a70880(FUbiClient *Client);

// TArray::Remove: the requests can own memory. The unit is in versus_ubi_client_tick_requests.cpp.
template<> void TArray<FUbiRequest>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~FUbiRequest();
    FArray::Remove(Index, Count, sizeof(FUbiRequest));
}

// FUbiClient::JoinLobbyAnswered
void FUbiClient::JoinLobbyAnswered(BYTE Result, INT Reason, INT C, INT GroupId, INT LobbyId)
{
    if (WantedLobby == -1)
        return;
    if (Result == UBI_RESULT_Ok) {
        CurrentLobby = FindLobby(LobbyId, GroupId);
        FUbiLobby *Lobby = &(*Lobbies)(CurrentLobby);
        Pinger.RemoveAllRooms();
        Lobby->Rooms.RemoveAll();
        if (State == 2) {
            CreateRoom();
            UnkFunc_10a70880(this);
        } else {
            Owner->NotifyOnLineEvent(0x62);
            if (unk_4b7)
                JoinMatch(-1, -1, -1, 1);
        }
    } else if (Reason == 12) {
        CurrentLobby = WantedLobby;
        Owner->NotifyOnLineEvent(0x62);
    } else {
        ResetAddressQueries();
        Room.unk_410 = 0;
        JoinFailed(Reason);
        State = 0;
        Owner->NotifyOnLineEvent(0x64);
        CurrentLobby = -1;
    }
    WantedLobby = -1;
}

// FUbiClient::PlayerLeft: someone left the player's own room, or a lobby.
void FUbiClient::PlayerLeft(const ANSICHAR *Name, INT RoomId, INT LobbyId)
{
    INT Lobby;
    if (Room.unk_410 && Room.GroupId == RoomId && Room.RoomId == LobbyId) {
        Lobby = FindLobby(LobbyId, Room.unk_4);
        if (Lobby != -1) {
            (*Lobbies)(Lobby).NumPlayers--;
            bEvents[0] = 1;
        }
        for (INT i = 0; i < Players.Num(); i++) {
            if (appStricmp(Players(i).Name, appFromAnsi(Name, 0)) == 0) {
                if (State == 4) {
                    if (Players(i).AuthState == 2)
                        UnkFunc_10b357c0(CDKeyClient, &CDKeyServer, &Players(i).AuthId);
                    Owner->VirtualSlot94();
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
            bEvents[0] = 1;
        }
    }
}

// FUbiClient::CreateRoomAnswered
void FUbiClient::CreateRoomAnswered(BYTE Result, INT Reason, INT C, INT RoomId, INT LobbyId)
{
    ANSICHAR Version[0x21];
    if (Result == UBI_RESULT_Ok) {
        State = 4;
        unk_90 = RoomId;
        unk_98 = LobbyId;
        _itoa(GAME_VERSION, Version, 10);
        UnkFunc_10b3caf0(RoomId, LobbyId, GamePassword, 0, Version, 0x80);
    } else {
        ResetAddressQueries();
        Room.unk_410 = 0;
        JoinFailed(Reason);
        State = 0;
    }
}

// FUbiClient::MatchResults: every player's part of a finished match.
void FUbiClient::MatchResults(INT Query, BYTE Result, INT C, const FUbiPlayerResult *Results,
                              INT Count)
{
    INT i;
    for (i = Requests.Num() - 1; i >= 0; i--) {
        if (Requests(i).Type == UBIREQ_CreateRoom && Requests(i).unk_8 == Query)
            break;
    }
    if (i < 0)
        return;
    if (!Room.unk_20) {
        Requests.Remove(i);
        return;
    }
    if (Result == UBI_RESULT_Ok) {
        Scores.AddZeroed(Count);
        BYTE bFound = 0;
        for (INT Player = 0; Player < Count; Player++) {
            const FUbiMatchResult *PlayerResult = Results[Player].Result;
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
        Owner->NotifyMatchEvent(0xa7);
    } else {
        RequestStandings(0, 0);
        Owner->NotifyMatchEvent(0xa8);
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
