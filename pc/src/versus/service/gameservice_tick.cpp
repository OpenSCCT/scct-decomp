// gameservice_tick.cpp -- UGameServiceSubsystem::Tick

#include "gameservice.h"
#include "../ubi/ubi_globals.h"

#define LOGIN_TIMEOUT 12.0          // seconds

extern "C" __declspec(dllimport) long __cdecl time(long *Result);
extern "C" __declspec(dllimport) double __cdecl difftime(long End, long Start);

void AseUpdate();

// UGameServiceSubsystem::Tick
void UGameServiceSubsystem::Tick(FLOAT DeltaTime)
{
    if (GReportedClient)
        AseUpdate();
    if (bConnectionLost && Listener) {
        bConnectionLost = 0;
        NotifyLogonEvent(EVTLIVE_LOGON_CONNECTIONLOST);
    }
    if (!Client)
        return;
    TickPhase = TICKPHASE_InTick;
    if (!Client->IsConnecting()) {
        if (bStopAfterTick) {
            OnlineStop();
            TickPhase = TICKPHASE_Outside;
            return;
        }
        if (ConnectResult == CONNECT_Failed) {
            ConnectResult = CONNECT_NoNews;
            Logout(0);
            NotifyLogonEvent(EVTLIVE_LOGON_CANNOTACCESSSERVICE);
        } else if (ConnectResult == CONNECT_Connected) {
            if (Client->LoginState != LOGIN_AtRouter) {
                Client->SendLoginWaitModule(appToAnsi(*Accounts(CurrentAccount).Name, 0));
            } else {
                switch (Client->LogonPurpose) {
                case 2:
                    Client->SendLogin(appToAnsi(*Accounts(CurrentAccount).Name, 0),
                                             appToAnsi(*NewName, 0), GServiceVersion, 1);
                    break;
                case 1:
                    Client->SendNewUserRequest(GServiceVersion,
                                             appToAnsi(*Accounts(CurrentAccount).Name, 0),
                                             appToAnsi(*Accounts(CurrentAccount).Password, 0),
                                             "", "", "", "");
                    break;
                case 0:
                    Client->StartAddressService();
                    Client->SendLogin(appToAnsi(*Accounts(CurrentAccount).Name, 0),
                                             appToAnsi(*Accounts(CurrentAccount).Password, 0),
                                             GServiceVersion, 1);
                    NotifyLogonEvent(EVTGS_LOGON_CONNECTED);
                    break;
                }
            }
            ConnectResult = CONNECT_NoNews;
        }
        TickPhase = TICKPHASE_InClient;
        Client->Tick();
        TickPhase = TICKPHASE_InTick;
        if (bStopAfterTick) {
            OnlineStop();
            TickPhase = TICKPHASE_Outside;
            return;
        }
    } else {
        if (Client->ConnectStartTime && difftime(time(0),
            Client->ConnectStartTime) > LOGIN_TIMEOUT) {
            Client->StopThread();
            ConnectResult = CONNECT_NoNews;
            Logout(0);
            NotifyLogonEvent(EVTLIVE_LOGON_CANNOTACCESSSERVICE);
        }
    }
    TickPhase = TICKPHASE_Outside;
}

// Scaffolding for the link, not part of the unit.
void Driver_Tick(UGameServiceSubsystem *Service, FLOAT DeltaTime)
{
    Service->UGameServiceSubsystem::Tick(DeltaTime);
}

// Never a unit of its own. The function is matched in service/ubi_client_match_info.cpp; this is
// the same body for the class as service/gameservice.h declares it. Names are invented apart from
// the Windows calls.

// The link reads the functions below as context. Other sources record them.

// FUbiClient::StopThread: gives the thread three seconds.
void FUbiClient::StopThread()
{
    EnterCriticalSection(&ThreadSection);
    SignalStop();
    WaitForStop(3000);
    Close();
    bThreadRunning = 0;
    LeaveCriticalSection(&ThreadSection);
}
