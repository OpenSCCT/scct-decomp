// online_client_names.cpp -- the names and passwords that the menus give to the online client
//
// All names are invented.
#include "online_client.h"

// COnlineClient::Set23ed: a text of up to 24 characters with an unknown use.
void COnlineClient::Set23ed(const TCHAR *Text)
{
    appStrcpy(unk_23ed, appToAnsi(Text));
}

// COnlineClient::SetUserName: the name of the account.
void COnlineClient::SetUserName(const TCHAR *Text)
{
    appStrcpy(UserName, appToAnsi(Text));
}

// COnlineClient::SetUserPassword: the password of the account.
void COnlineClient::SetUserPassword(const TCHAR *Text)
{
    appStrcpy(UserPassword, appToAnsi(Text));
}

// COnlineClient::SetNewPassword: the password that the account shall have from now on.
void COnlineClient::SetNewPassword(const TCHAR *Text)
{
    appStrcpy(NewPassword, appToAnsi(Text));
}

// COnlineClient::SetCdKey: the key of the player's copy, for the activation and for the login after it.
void COnlineClient::SetCdKey(const TCHAR *Key)
{
    appStrcpy(CdKey.Key, appToAnsi(Key));
    appStrcpy(Activation.Key, appToAnsi(Key));
}
