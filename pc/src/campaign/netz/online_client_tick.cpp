// online_client_tick.cpp -- what the online client does in every frame
//
// The name is invented.
#include "online_client.h"

// How long the library may work in one frame, in milliseconds. guess: from their use in Tick
enum { TICK_LIMIT = 500, TICK_DISPATCH_LIMIT = 800 };

// COnlineClient::Tick: takes every part of the client one step further.
void COnlineClient::Tick()
{
    switch (PendingAction) {
    case PENDING_Login:
        StopLoginThread();
        return;
    case PENDING_CdKey:
        ActivateCdKey();
        break;
    case PENDING_JoinRoom:
    case PENDING_CreateRoom:
        AuthorizeCdKey();
        break;
    }

    switch (LoginState) {
    case ONLINE_LoggedOut:
        EnterCriticalSection(&GOnlineLock);
        TickAccounts(TICK_LIMIT, TICK_DISPATCH_LIMIT);
        LeaveCriticalSection(&GOnlineLock);
        break;
    case ONLINE_LoggedIn:
        EnterCriticalSection(&GOnlineLock);
        if (!TickAccounts(TICK_LIMIT, TICK_DISPATCH_LIMIT)) {
            LoginState = ONLINE_LoggedOut;
            LeaveCriticalSection(&GOnlineLock);
            return;
        }
        TickQueries(TICK_LIMIT, TICK_DISPATCH_LIMIT);
        TickLobby(TICK_LIMIT, TICK_DISPATCH_LIMIT);
        if (CdKeyProcess) {
            UbiCdKeyTick(CdKeyProcess, TICK_LIMIT);
        }
        LeaveCriticalSection(&GOnlineLock);
        TickChat();
        TickAddress();
        if (GPingTicks >= 10) {
            TickPings();
            GPingTicks = 0;
        }
        if (bServerBrowser) {
            AseUpdate();
        }
        break;
    }
    GPingTicks++;
}
