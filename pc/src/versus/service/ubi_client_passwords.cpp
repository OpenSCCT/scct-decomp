// ubi_client_passwords.cpp -- the passwords the ubi.com client keeps
//
// Class and method names are ours.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"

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

// FUbiClient::GetRoomName
void FUbiClient::GetRoomName(ANSICHAR *Name)
{
    strncpy(Name, RoomName, sizeof(RoomName));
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

// Scaffolding for the link, not part of the unit.
void Driver_Passwords(FUbiClient *Client, ANSICHAR *Text)
{
    Client->SetRoomName(Text);
    Client->SetGamePassword(Text);
    Client->ClearGamePassword();
    Client->RestoreGamePassword();
    Client->GetRoomName(Text);
    Client->GetSavedPassword(Text);
    Client->GetGamePassword(Text);
    Client[1].SetRoomName(Text + 1);
    Client[1].SetGamePassword(Text + 1);
    Client[1].ClearGamePassword();
    Client[1].RestoreGamePassword();
    Client[1].GetRoomName(Text + 1);
    Client[1].GetSavedPassword(Text + 1);
    Client[1].GetGamePassword(Text + 1);
}
