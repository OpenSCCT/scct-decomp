// versus_gameservice_lobby_link.cpp -- the client's passwords and rooms as link context
//
// This file is never a unit of its own. The linker picks the registers a caller passes from the
// function it calls, so units name this file as ltcg_context. The password functions and
// LeaveRoom follow the units of versus_ubi_client_*.cpp; DisconnectPlayers only reads what the
// real function is known to read.
#include "versus_gameservice.h"

const ANSICHAR UBI_GAME_NAME[] = "SPLINTERCELL3PCADVERS";

// FGameServiceClient::SetServerPassword (0x178530)
void FGameServiceClient::SetServerPassword(const ANSICHAR *Password)
{
    strncpy(ServerPassword, Password, sizeof(ServerPassword));
}

// FGameServiceClient::SetGamePassword (0x178550)
void FGameServiceClient::SetGamePassword(const ANSICHAR *Password)
{
    strncpy(GamePassword, Password, sizeof(GamePassword));
    strncpy(SavedPassword, Password, sizeof(SavedPassword));
}

// FGameServiceClient::ClearGamePassword (0x178580)
void FGameServiceClient::ClearGamePassword()
{
    memset(GamePassword, 0, sizeof(GamePassword));
}

// FGameServiceClient::RestoreGamePassword (0x1785a0)
void FGameServiceClient::RestoreGamePassword()
{
    strncpy(GamePassword, SavedPassword, sizeof(GamePassword));
}

// FGameServiceClient::GetSavedPassword (0x1785e0)
void FGameServiceClient::GetSavedPassword(ANSICHAR *Password)
{
    strncpy(Password, SavedPassword, sizeof(SavedPassword));
}

// FGameServiceClient::GetGamePassword (0x178600)
void FGameServiceClient::GetGamePassword(ANSICHAR *Password)
{
    strncpy(Password, GamePassword, sizeof(GamePassword));
}

// FGameServiceClient::LeaveRoom (0x172890)
void FGameServiceClient::LeaveRoom()
{
    bInMatch = 1;
    UnkFunc_10b3cb00(unk_83c, unk_844);
    unk_828 = 1;
    unk_834 = CurrentLobby;
    UnkFunc_10b3cc40(UBI_GAME_NAME);
}

// FGameServiceClient::CheckWaitingCDKeys (0x178970)
void FGameServiceClient::CheckWaitingCDKeys()
{
    for (INT i = 0; i < unk_62c.Num(); i++)
        if (*(INT *)unk_62c(i).unk_68 == 2)
            UnkFunc_10b3c950((const ANSICHAR *)&unk_62c(i));
    UnkFunc_10b3c950((const ANSICHAR *)unk_644);
}
