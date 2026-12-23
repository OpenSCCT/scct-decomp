// versus_ubi_client_thread_run.cpp -- the thread of the ubi.com client finds a server to log on to
//
// Class, method and member names are ours.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"
#include "versus_gameservice_subsystem.h"

// How far the client is with its servers.
enum { LOGIN_None = 0, LOGIN_Trying = 1, LOGIN_Connected = 2, LOGIN_Moved = 4 };

// FUbiClient::Run: the body of the thread. It tries each router in turn, or the one address that
// RequestMatchInfo was given.
DWORD FUbiClient::Run()
{
    EnterCriticalSection(&ThreadSection);
    if (!LoadServers(Owner->CurrentAccount != -1 ? *Owner->Accounts(Owner->CurrentAccount).Name
                                                 : L"noname")) {
        Owner->unk_44 = 1;
        LoginState = LOGIN_None;
    } else {
        BYTE bConnected = 0;
        if (LoginState == LOGIN_Trying) {
            INT Count = Routers.Num();
            for (INT i = 0; i < Count; i++) {
                if (bConnected)
                    break;
                if (UnkFunc_10b3c910(Routers(i).Address, Routers(i).Port)) {
                    LoginState = LOGIN_Connected;
                    bConnected = 1;
                }
            }
            if (bConnected)
                Owner->unk_44 = 0;
        } else if (UnkFunc_10b3c910(ThreadAddress, ThreadPort)) {
            LoginState = LOGIN_Moved;
            bConnected = 1;
        }
        if (bConnected) {
            Owner->unk_44 = 0;
        } else {
            LoginState = LOGIN_None;
            Owner->unk_44 = 1;
        }
    }
    LeaveCriticalSection(&ThreadSection);
    return 0;
}

// Scaffolding for the link, not part of the unit.
FUbiClient *Driver_NewClient(UGameServiceSubsystem *Service)
{
    return new FUbiClient(Service);
}
