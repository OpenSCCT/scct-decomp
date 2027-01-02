// online_client_error_sources.cpp -- which part of the ubi.com service an error of the client is from
//
// The names are invented.
#include "online_client.h"

// COnlineClient::GetErrorText: what the player reads for the last error.
void COnlineClient::GetErrorText(INT Source, INT Code, TCHAR *Text)
{
    switch (Source) {
    case ERRORFROM_Account:
        GetAccountErrorText(Code, Text);
        break;
    case ERRORFROM_Login:
        GetLoginErrorText(Code, Text);
        break;
    case ERRORFROM_Friends:
        GetFriendsErrorText(Code, Text);
        break;
    case ERRORFROM_Lobby:
        GetLobbyErrorText(Code, Text);
        break;
    case ERRORFROM_CdKey:
        GetCdKeyErrorText(Code, Text);
        break;
    }
}
