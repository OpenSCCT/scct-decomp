// gameservice_lobby_link.cpp -- the client's passwords and rooms as link context
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so units name this file as ltcg_context. The password functions and
// LeaveRoom follow the units of versus_ubi_client_*.cpp;
#include "gameservice.h"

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
