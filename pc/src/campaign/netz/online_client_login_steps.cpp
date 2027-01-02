// online_client_login_steps.cpp -- the steps of the login, one in each turn of the thread
//
// All names are invented.
#include "online_client.h"

// The code for a service that could not be reached. guess
enum { ERROR_NoService = 0x5209 };

// COnlineClient::TickLoginThread: takes the login one step further.
void COnlineClient::TickLoginThread()
{
    bool bDone;
    switch (LoginState) {
    case ONLINE_ToRouter:
        LoginState = ONLINE_Busy;
        ReadServiceHost();
        bDone = DownloadServers();
        break;
    case 3:
        LoginState = ONLINE_Busy;
        SendNewAccount();
        return;
    case 4:
        LoginState = ONLINE_Busy;
        SendAccountLogin();
        return;
    case 5:
        LoginState = ONLINE_Busy;
        bDone = OpenRouters();
        break;
    case 6:
        LoginState = ONLINE_Busy;
        SendWaitServerLogin();
        return;
    case 7:
        LoginState = ONLINE_Busy;
        bDone = OpenWaitServer();
        break;
    case 8:
        LoginState = ONLINE_Busy;
        EnterCriticalSection(&GOnlineLock);
        SendLoginWaitModule(UserName);
        LeaveCriticalSection(&GOnlineLock);
        return;
    default:
        return;
    }
    if (!bDone) {
        LoginState = ONLINE_LoggedOut;
        PendingAction = PENDING_Login;
        SetError(ERRORFROM_Login, ERROR_NoService, 1);
    }
}
