// versus_ubi_client_passwords.cpp -- the passwords the ubi.com client keeps
//
// Class and method names are ours.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"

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

// FUbiClient::GetServerPassword
void FUbiClient::GetServerPassword(ANSICHAR *Password)
{
    strncpy(Password, ServerPassword, sizeof(ServerPassword));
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
    Client->SetServerPassword(Text);
    Client->SetGamePassword(Text);
    Client->ClearGamePassword();
    Client->RestoreGamePassword();
    Client->GetServerPassword(Text);
    Client->GetSavedPassword(Text);
    Client->GetGamePassword(Text);
    Client[1].SetServerPassword(Text + 1);
    Client[1].SetGamePassword(Text + 1);
    Client[1].ClearGamePassword();
    Client[1].RestoreGamePassword();
    Client[1].GetServerPassword(Text + 1);
    Client[1].GetSavedPassword(Text + 1);
    Client[1].GetGamePassword(Text + 1);
}
