// online_client_errors.cpp -- what the player reads when the ubi.com service refuses something
//
// All names of functions are invented. The names of the texts are those of the localization files.
#include "online_client.h"

// The texts of this file stand in one localization file.
#define PREGAME_TEXT(Section, Key) Localize(Section, Key, L"Localization\\PreGame_PC", 0, 0, 1)

// COnlineClient::GetAccountErrorText: what went wrong with the account of the player.
void COnlineClient::GetAccountErrorText(INT Code, TCHAR *Text)
{
    switch (Code) {
    case 4:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"LoginAccountInvalidAccount"), 0xff);
        break;
    case 0xf:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"LoginAccountInvalidPassword"), 0xff);
        break;
    case 1:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"CreateAccountNameExist"), 0xff);
        break;
    case 2:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"CreateAccountNameMalformed"), 0xff);
        break;
    case 3:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"CreateAccountNameForbidden"), 0xff);
        break;
    case 5:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"CreateAccountNameReserved"), 0xff);
        break;
    case 0xb:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"CreateAccountPwdMalformed"), 0xff);
        break;
    case 0xd:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"CreateAccountPwdForbidden"), 0xff);
        break;
    case 0x1e:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ModifyAccountInvalidCountry"), 0xff);
        break;
    case 0x1f5:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"LoginAccountBannedAccount"), 0xff);
        break;
    case 0x64:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"CreateAccountDBFailed"), 0xff);
        break;
    case 0x1f6:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"LoginAccountBlockedAccount"), 0xff);
        break;
    default:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ErrorRouterUnknownError"), 0xff);
        break;
    case 0x200:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"LoginAccountLockedAccount"), 0xff);
        break;
    }
}

// COnlineClient::GetLoginErrorText: what went wrong at the login.
void COnlineClient::GetLoginErrorText(INT Code, TCHAR *Text)
{
    switch (Code) {
    case 1:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ErrorRouterNotRegistered"), 0xff);
        break;
    case 2:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ErrorRouterPasswordNotCorrect"), 0xff);
        break;
    case 3:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ErrorRouterNotDisconnected"), 0xff);
        break;
    case 5:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ErrorRouterFriendsNotAvailable"), 0xff);
        break;
    case 6:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ErrorRouterNameAlreadyUsed"), 0xff);
        break;
    case 7:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ErrorRouterPlayerNotConnected"), 0xff);
        break;
    case 8:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ErrorRouterPlayerNotRegistered"), 0xff);
        break;
    case 9:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ErrorRouterPlayerConnected"), 0xff);
        break;
    case 0xa:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ErrorRouterPlayerAlreadyRegistered"),
                   0xff);
        break;
    case 0xb:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ErrorRouterClientVersionTooOld"), 0xff);
        break;
    case 4:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"LoginAccountInvalidAccount"), 0xff);
        break;
    case 0xf:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"LoginAccountInvalidPassword"), 0xff);
        break;
    case 0x32:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ErrorRouterClientIncompatible"), 0xff);
        break;
    case 0x1f6:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"LoginAccountBlockedAccount"), 0xff);
        break;
    case 0x1f5:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"LoginAccountBannedAccount"), 0xff);
        break;
    case 0xc:
    case 0xd:
    case 0x64:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"LoginAccountDBFailed"), 0xff);
        break;
    case 0x200:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"LoginAccountLockedAccount"), 0xff);
        break;
    default:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"ErrorRouterUnknownError"), 0xff);
        break;
    case 0x520a:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"LoginAccountInternalError"), 0xff);
        break;
    case 0x5209:
        appStrncpy(Text, PREGAME_TEXT(L"AUTHENTICATION", L"LoginAccountServiceNotAvailable"), 0xff);
        break;
    }
}

// COnlineClient::GetFriendsErrorText: what went wrong with the friends.
void COnlineClient::GetFriendsErrorText(INT Code, TCHAR *Text)
{
    switch (Code) {
    case 0xc:
    case 0xd:
        appStrncpy(Text, PREGAME_TEXT(L"FRIENDSLIST", L"ErrorFriendsDatabaseFailed"), 0xff);
        break;
    case 0xe:
        appStrncpy(Text, PREGAME_TEXT(L"FRIENDSLIST", L"ErrorFriendsFriendsNotExist"), 0xff);
        break;
    case 0xf:
        appStrncpy(Text, PREGAME_TEXT(L"FRIENDSLIST", L"ErrorFriendsNotInArena"), 0xff);
        break;
    case 0x10:
        appStrncpy(Text, PREGAME_TEXT(L"FRIENDSLIST", L"ErrorFriendsNotOnline"), 0xff);
        break;
    case 0x11:
        appStrncpy(Text, PREGAME_TEXT(L"FRIENDSLIST", L"ErrorFriendsNotInSession"), 0xff);
        break;
    case 0x12:
        appStrncpy(Text, PREGAME_TEXT(L"FRIENDSLIST", L"ErrorFriendsPlayerIgnore"), 0xff);
        break;
    case 0x13:
        appStrncpy(Text, PREGAME_TEXT(L"FRIENDSLIST", L"ErrorFriendsAlreadyConnected"), 0xff);
        break;
    case 0x14:
        appStrncpy(Text, PREGAME_TEXT(L"FRIENDSLIST", L"ErrorFriendsNoMorePlayers"), 0xff);
        break;
    case 0x2f:
        appStrncpy(Text, PREGAME_TEXT(L"FRIENDSLIST", L"ErrorFriendsNoPlayerScore"), 0xff);
        break;
    case 0x30:
        appStrncpy(Text, PREGAME_TEXT(L"FRIENDSLIST", L"ErrorFriendsSearchPlayerFinished"), 0xff);
        break;
    case 0x38:
        appStrncpy(Text, PREGAME_TEXT(L"FRIENDSLIST", L"ErrorFriendsCoreOnline"), 0xff);
        break;
    case 0x39:
        appStrncpy(Text, PREGAME_TEXT(L"FRIENDSLIST", L"ErrorFriendsInboxFull"), 0xff);
        break;
    default:
        appStrncpy(Text, PREGAME_TEXT(L"FRIENDSLIST", L"ErrorFriendsUnknownError"), 0xff);
        break;
    }
}

// COnlineClient::GetLobbyErrorText: what went wrong in the lobby.
void COnlineClient::GetLobbyErrorText(INT Code, TCHAR *Text)
{
    switch (Code) {
    case 1:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorGroupNotExist"), 0xff);
        break;
    case 2:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorGameNotAllowed"), 0xff);
        break;
    case 4:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorSpectatorNotAllowed"), 0xff);
        break;
    case 5:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorNomorePlayerAllowed"), 0xff);
        break;
    case 6:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorNoMoreSpectatorsAllowed"), 0xff);
        break;
    case 7:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorNoMoreMembersAllowed"), 0xff);
        break;
    case 8:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorMemberNotRegistered"), 0xff);
        break;
    case 9:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorGameInProgress"), 0xff);
        break;
    case 0xa:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorWrongGameVersion"), 0xff);
        break;
    case 0xb:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorPasswordNotCorrect"), 0xff);
        break;
    case 0xc:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorAlreadyInGroup"), 0xff);
        break;
    case 0xd:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorNotMaster"), 0xff);
        break;
    case 0xe:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorNotInGroup"), 0xff);
        break;
    case 0xf:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorMinPlayerNotReach"), 0xff);
        break;
    case 0x10:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorConnectAddConnection"), 0xff);
        break;
    case 0x11:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorConnectSendLogin"), 0xff);
        break;
    case 0x12:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorErrorLoginMessage"), 0xff);
        break;
    case 0x13:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorNoHostLobbyServer"), 0xff);
        break;
    case 0x14:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorLobbyServerDisconnected"), 0xff);
        break;
    case 0x15:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorInvalidGroupName"), 0xff);
        break;
    case 0x16:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorInvalidGameType"), 0xff);
        break;
    case 0x17:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorNoMoreGameModule"), 0xff);
        break;
    case 0x18:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorCreateNotAllowed"), 0xff);
        break;
    case 0x19:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorGroupClosed"), 0xff);
        break;
    case 0x1a:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorWrongGroupType"), 0xff);
        break;
    case 0x1b:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorMemberNotFound"), 0xff);
        break;
    case 0x1e:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorMatchNotExist"), 0xff);
        break;
    case 0x1f:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorMatchNotFinished"), 0xff);
        break;
    case 0x20:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorGameNotInitiated"), 0xff);
        break;
    case 0x21:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorBeginAlreadyDone"), 0xff);
        break;
    case 0x22:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorMatchAlreadyFinishedForYou"), 0xff);
        break;
    case 0x23:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorMatchScoreSubmissionFail"), 0xff);
        break;
    case 0x24:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorMatchScoreSubmissionAlreadySent"),
                   0xff);
        break;
    case 0x25:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorMatchResultProcessNotFinished"), 0xff);
        break;
    case 0x26:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorMemberBanned"), 0xff);
        break;
    case 0x27:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorPasseportFailed"), 0xff);
        break;
    case 0x28:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorNotCreator"), 0xff);
        break;
    case 0x29:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorGameNotFinished"), 0xff);
        break;
    case 0x2a:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorPassportTimeOut"), 0xff);
        break;
    case 0x2b:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorPassportNotFound"), 0xff);
        break;
    case 0x2c:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorGroupAlreadyExist"), 0xff);
        break;
    case 0x520b:
        appStrncpy(Text, Localize(L"COMMON", L"SessionKickMsg", L"Localization\\PreGameMenus", 0, 0, 1),
                   0xff);
        break;
    default:
        appStrncpy(Text, PREGAME_TEXT(L"LOBBY", L"LobbyErrorUnknownLobbyError"), 0xff);
        break;
    }
}

// COnlineClient::GetCdKeyErrorText: what went wrong with the CD key.
void COnlineClient::GetCdKeyErrorText(INT Code, TCHAR *Text)
{
    switch (Code) {
    case 1:
        appStrncpy(Text, PREGAME_TEXT(L"CDKEY", L"CDkeyServerTimeout"), 0xff);
        break;
    case 2:
        appStrncpy(Text, PREGAME_TEXT(L"CDKEY", L"InvalidCDKey"), 0xff);
        break;
    case 4:
        appStrncpy(Text, PREGAME_TEXT(L"CDKEY", L"CDKeyAlreayOnline"), 0xff);
        break;
    case 3:
    case 5:
        appStrncpy(Text, PREGAME_TEXT(L"CDKEY", L"CDkeyServerError"), 0xff);
        break;
    default:
        appStrncpy(Text, PREGAME_TEXT(L"CDKEY", L"LobbyErrorUnknownLobbyError"), 0xff);
        break;
    }
}
