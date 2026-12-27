// gameservice_join.cpp -- leaving and locking a match

#include "gameservice_match.h"
#include "../game/lan/lan_settings.h"
#include "gameservice.h"

// UGameServiceSubsystem::UnlockMatch
void UGameServiceSubsystem::UnlockMatch()
{
    ANSICHAR Password[0x80];
    Password[0] = 0;
    Client->MatchInfo.bLocked = 0;
    Client->ClearGamePassword();
    Client->SendUpdateGroupSettings(Client->Room.RoomId, Client->GetLobbyId(), -1, -1, -1, -1, -1,
        Password,
                             &Client->MatchInfo, sizeof(Client->MatchInfo), 0, 0);
    server_locked = 0;
}

// UGameServiceSubsystem::LockMatch
void UGameServiceSubsystem::LockMatch()
{
    ANSICHAR Password[0x80];
    Client->GetSavedPassword(Password);
    INT Length = strlen(Password);
    if (Length) {
        Client->MatchInfo.bLocked = 1;
        Client->RestoreGamePassword();
        Client->SendUpdateGroupSettings(Client->Room.RoomId, Client->GetLobbyId(), -1, -1, -1, -1, -1,
                                 Password, &Client->MatchInfo, sizeof(Client->MatchInfo), 0, 0);
        server_locked = 1;
    }
}

// UGameServiceSubsystem::UpdateMatch
void UGameServiceSubsystem::UpdateMatch()
{
    ANSICHAR Password[0x80];
    if (Client->State == UBI_LADDER_MATCH) {
        Client->GetGamePassword(Password);
        Client->SendUpdateGroupSettings(Client->Room.RoomId, Client->GetLobbyId(), -1, -1, -1, -1, -1,
                                 Password, &Client->MatchInfo, sizeof(Client->MatchInfo), 0, 0);
    }
}

// UGameServiceSubsystem::MatchQueryLeaveMatch
void UGameServiceSubsystem::MatchQueryLeaveMatch()
{
    if (Client->Room.bValid) {
        Client->LeaveRoom();
        Client->Room.bValid = 0;
    }
    GameInfo = 0;
    ResultsTimeout = GNever;
    if (Client->State == UBI_LADDER_MATCH)
        Client->CheckWaitingCDKeys();
    memset(&Client->AuthId, 0, sizeof(Client->AuthId) + sizeof(Client->OwnAddresses));
    Client->Players.Empty(4);
    Client->State = UBISTATE_None;
    Client->QueryHandles[0] = 0xff;
    Client->QueryHandles[1] = 0xff;
    Client->QueryHandles[2] = 0xff;
    Client->QueryHandles[3] = 0xff;
    Client->QueryRoom = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_Join(UGameServiceSubsystem *Service)
{
    Service->UGameServiceSubsystem::LockMatch();
    Service->UGameServiceSubsystem::UnlockMatch();
    Service->UGameServiceSubsystem::UpdateMatch();
    Service->UGameServiceSubsystem::MatchQueryLeaveMatch();
}

// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so units name this file as ltcg_context. The password functions and
// LeaveRoom follow the units of versus_ubi_client_*.cpp;

// The link reads the functions below as context. Other sources record them.

// The CD key library.
int __stdcall UbiCdKeyValidate(void *Client, void *Game, const FAuthId *AuthId,
                               const ANSICHAR *Name, INT Version);
int __stdcall UbiCdKeyDisconnect(void *Client, void *Game, const FAuthId *AuthId);
int __stdcall UbiCdKeyAnswerState(void *Client, void *Game, const FAuthId *AuthId, INT State);

void StopServerReport();

// FUbiClient::SetRoomName
void FUbiClient::SetRoomName(const ANSICHAR *Name)
{
    strncpy(RoomName, Name, sizeof(RoomName));
}

// FUbiClient::SetGamePassword
void FUbiClient::SetGamePassword(const ANSICHAR *Password)
{
    strncpy(GamePassword, Password, sizeof(GamePassword));
    strncpy(SavedPassword, Password, sizeof(SavedPassword));
}

// FUbiClient::ClearGamePassword
void FUbiClient::ClearGamePassword()
{
    memset(GamePassword, 0, sizeof(GamePassword));
}

// FUbiClient::RestoreGamePassword
void FUbiClient::RestoreGamePassword()
{
    strncpy(GamePassword, SavedPassword, sizeof(GamePassword));
}

// FUbiClient::GetSavedPassword
void FUbiClient::GetSavedPassword(ANSICHAR *Password)
{
    strncpy(Password, SavedPassword, sizeof(SavedPassword));
}

// FUbiClient::GetGamePassword
void FUbiClient::GetGamePassword(ANSICHAR *Password)
{
    strncpy(Password, GamePassword, sizeof(GamePassword));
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

// FUbiClient::CheckWaitingCDKeys
void FUbiClient::CheckWaitingCDKeys()
{
    for (INT i = 0; i < Players.Num(); i++) {
        if (Players(i).AuthState == 2) {
            UbiCdKeyDisconnect(CDKeyClient, &CDKeyServer, &Players(i).AuthId);
            Players(i).AuthState = 1;
        }
    }
    UbiCdKeyDisconnect(CDKeyClient, &CDKeyServer, &AuthId);
    StopServerReport();
}
