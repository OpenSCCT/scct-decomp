// versus_ubi_client_match_info.cpp -- the thread that asks a host about its match
//
// Class, method and member names are ours.
#include "versus_build.h"
#include "versus_ubi_client.h"

// FUbiClient::StartThread
BYTE FUbiClient::StartThread()
{
    EnterCriticalSection(&ThreadSection);
    FUbiThread *Worker = &Thread;
    Worker->SetSuspended(0);
    Worker->Close();
    bThreadRunning = Worker->Create(0, 0) >= 0;
    LeaveCriticalSection(&ThreadSection);
    return bThreadRunning;
}

// FUbiClient::StopThread: gives the thread three seconds.
void FUbiClient::StopThread()
{
    EnterCriticalSection(&ThreadSection);
    FUbiThread *Worker = &Thread;
    Worker->SignalStop();
    Worker->WaitForStop(3000);
    Worker->Close();
    bThreadRunning = 0;
    LeaveCriticalSection(&ThreadSection);
}

// FUbiClient::RequestMatchInfo: has the thread ask the host at this address.
void FUbiClient::RequestMatchInfo(const ANSICHAR *Address, _WORD Port)
{
    LoginState = LoginState ? 3 : 1;
    strncpy(ThreadAddress, Address, sizeof(ThreadAddress));
    ThreadPort = Port;
    if (bThreadRunning)
        StopThread();
    StartThread();
}

// Scaffolding for the link, not part of the unit.
void Driver_MatchInfo(FUbiClient *Client, const ANSICHAR *Address, INT *Values)
{
    Client[0].RequestMatchInfo(Address, Values[0]);
    Client[1].RequestMatchInfo(Address + 1, Values[1]);
    Client[2].StopThread();
}
