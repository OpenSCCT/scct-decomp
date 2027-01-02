// online_client_account_events.cpp -- what the ubi.com service reports about the player's account
//
// The names of these methods are those of the library's interface, which are invented as well.
#include "online_client.h"

// Unk_109626a0: starts the session of the two players. guess: from its place after the login
void Unk_109626a0();

// COnlineClient::OnLogin: the router took the name and the password.
void COnlineClient::OnLogin(unsigned char Result, int Error)
{
    if (!bCancelled) {
        if (Result == UBI_ANSWER_OK) {
            SendJoinWaitModule();
            return;
        }
        SetError(ERRORFROM_Login, Error, 1);
    }
    LoginState = ONLINE_LoggedOut;
    CloseRouter();
    PendingAction = PENDING_Login;
}

// COnlineClient::OnLoginWaitModule: the login is complete. Everything else starts here.
void COnlineClient::OnLoginWaitModule(unsigned char Result, int Error)
{
    if (bCancelled) {
        LoginState = ONLINE_LoggedOut;
        CloseRouter();
        return;
    }

    if (Result == UBI_ANSWER_OK) {
        if (!bChangePassword) {
            PendingAction = PENDING_Login;
            LoginState = ONLINE_LoggedIn;
            AskNews();
            SendLoginFriends(0, 0);
            OpenLobby(GOnlineGameName, 1, 0);
            Unk_109626a0();
            AddressState = ADDRESS_Wanted;
            SendPlayerInfo(UserName);
        } else {
            SendModifyUser(NewPassword, "", "", "", "");
        }
    } else {
        SetError(ERRORFROM_Login, Error, 1);
        LoginState = ONLINE_LoggedOut;
        CloseRouter();
        PendingAction = PENDING_Login;
    }
}

// COnlineClient::OnSystemPage: the service has a text for the player.
void COnlineClient::OnSystemPage(int Number, const char *Text)
{
    switch (Number) {
    case 0:
        if (SecondPageProc) {
            SecondPageProc(SecondPageContext, Text);
        }
        break;
    case 1:
        if (ThirdPageProc) {
            ThirdPageProc(ThirdPageContext, Text);
        }
        break;
    case 2:
        if (FourthPageProc) {
            FourthPageProc(FourthPageContext, Text);
        }
        break;
    case 0xb9:
        if (FirstPageProc) {
            FirstPageProc(FirstPageContext, Text);
        }
        break;
    }
}

// COnlineClient::OnRouterLost: the connection to the service broke.
void COnlineClient::OnRouterLost()
{
    bRouterOpen = false;
    if (LoginState == ONLINE_LoggedIn) {
        LoginState = ONLINE_LoggedOut;
    }
}

// COnlineClient::OnModifyUser: the account has its new password.
void COnlineClient::OnModifyUser(unsigned char Result, int Error)
{
    bChangePassword = false;
    if (Result == UBI_ANSWER_OK) {
        PendingAction = PENDING_Login;
        LoginState = ONLINE_LoggedIn;
        AskNews();
        SendLoginFriends(0, 0);
        OpenLobby(GOnlineGameName, 1, 0);
        Unk_109626a0();
        AddressState = ADDRESS_Wanted;
        SendPlayerInfo(UserName);
    } else {
        SetError(ERRORFROM_Account, Error, 1);
        PendingAction = PENDING_Login;
        LoginState = ONLINE_LoggedOut;
        CloseRouter();
    }
}

// COnlineClient::OnMessageOfTheDay: the news of the service and of the game.
void COnlineClient::OnMessageOfTheDay(unsigned char Result, const char *UbiText,
                                      const char *GameText, int Error)
{
    if (Result == UBI_ANSWER_OK) {
        strncpy(UbiNews, UbiText, 0x200);
        strncpy(GameNews, GameText, 0x200);
        if (NewsProc) {
            NewsProc(NewsContext, UbiNews, GameNews);
        }
    } else {
        SetError(ERRORFROM_Login, Error, 1);
    }
}
