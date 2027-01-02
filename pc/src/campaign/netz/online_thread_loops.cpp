// online_thread_loops.cpp -- what the three threads of the ubi.com client do until they are stopped
//
// All names are invented.
#include "online_client.h"
#include "online_threads.h"

enum { WAIT_TIMEOUT = 0x102, STEP_MILLISECONDS = 50 };

// FOnlineChatThread::Run: looks for a chat server.
DWORD FOnlineChatThread::Run()
{
    while (WaitForSingleObject(StopEvent, STEP_MILLISECONDS) == WAIT_TIMEOUT) {
        GOnlineClient->ConnectChat();
    }
    return 0;
}

// FOnlineAddressThread::Run: looks for a server that names the outside address.
DWORD FOnlineAddressThread::Run()
{
    while (WaitForSingleObject(StopEvent, STEP_MILLISECONDS) == WAIT_TIMEOUT) {
        GOnlineClient->ConnectAddressService();
    }
    return 0;
}

// FOnlineLoginThread::Run: serves the router and takes the login one step further.
DWORD FOnlineLoginThread::Run()
{
    while (WaitForSingleObject(StopEvent, STEP_MILLISECONDS) == WAIT_TIMEOUT) {
        EnterCriticalSection(&GOnlineLock);
        GOnlineClient->TickAccounts(500, 800);
        LeaveCriticalSection(&GOnlineLock);
        GOnlineClient->TickLoginThread();
    }
    if (GOnlineClient->bCancelled) {
        GOnlineClient->bCancelled = false;
    }
    return 0;
}
