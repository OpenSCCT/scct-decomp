// versus_gameservice_lobby_link.cpp -- the client's passwords and rooms as link context
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so units name this file as ltcg_context. The password functions and
// LeaveRoom follow the units of versus_ubi_client_*.cpp;
#include "versus_gameservice.h"

// The CD key library.
int __stdcall UbiCdKeyValidate(void *Client, void *Game, const FAuthId *AuthId,
                               const ANSICHAR *Name, INT Version);
int __stdcall UnkFunc_10b357c0(void *Client, void *Game, const FAuthId *AuthId);
int __stdcall UnkFunc_10b357d0(void *Client, void *Game, const FAuthId *AuthId, INT State);

void UnkFunc_10a708a0();

// FUbiClient::SetServerPassword
void FUbiClient::SetServerPassword(const ANSICHAR *Password)
{
    strncpy(ServerPassword, Password, sizeof(ServerPassword));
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
    unk_4b8 = 1;
    UnkFunc_10b3cb00(Room.GroupId, Room.RoomId);
    unk_828 = 1;
    PreviousLobby = CurrentLobby;
    UnkFunc_10b3cc50(UBI_GAME_NAME);
}

// FUbiClient::CheckWaitingCDKeys
void FUbiClient::CheckWaitingCDKeys()
{
    for (INT i = 0; i < Players.Num(); i++) {
        if (Players(i).AuthState == 2) {
            UnkFunc_10b357c0(CDKeyClient, &CDKeyServer, &Players(i).AuthId);
            Players(i).AuthState = 1;
        }
    }
    UnkFunc_10b357c0(CDKeyClient, &CDKeyServer, &AuthId);
    UnkFunc_10a708a0();
}
