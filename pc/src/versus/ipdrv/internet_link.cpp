// internet_link.cpp -- IpDrv.InternetLink: host names, addresses and URLs for script

#include "ipdrv_links.h"
#include "../engine/url.h"
#include "../core/critical_lock.h"
#include "../core/core_globals.h"

inline void AInternetLink::eventResolved(FIpAddr Addr)
{
    struct {
        FIpAddr Addr;
    } Parms;
    Parms.Addr = Addr;
    ProcessEvent(FindFunctionChecked((EName)NAME_Resolved), &Parms, 0);
}

inline void AInternetLink::eventResolveFailed()
{
    ProcessEvent(FindFunctionChecked((EName)NAME_ResolveFailed), 0, 0);
}

// AInternetLink::AInternetLink
AInternetLink::AInternetLink()
{
    FString Error;
    InitSockets(Error);
    LinkMode = MODE_Text;
    ReceiveMode = RMODE_Event;
    DataPending = 0;
    Port = 0;
    Socket = INVALID_SOCKET;
    RemoteSocket = INVALID_SOCKET;
}

// AInternetLink::Destroy
void AInternetLink::Destroy()
{
    if (Socket != INVALID_SOCKET) {
        closesocket(Socket);
        Socket = INVALID_SOCKET;
    }
    AActor::Destroy();
}

// AInternetLink::Tick: reports the host name lookup once its thread is done.
UBOOL AInternetLink::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    INT Result = AActor::Tick(DeltaTime, TickType);
    if (PrivateResolveInfo && PrivateResolveInfo->Resolved()) {
        if (PrivateResolveInfo->GetError()) {
            eventResolveFailed();
        } else {
            FIpAddr Result;
            Result.Addr = PrivateResolveInfo->Addr.S_un.S_addr;
            Result.Addr = htonl(Result.Addr);
            Result.Port = 0;
            eventResolved(Result);
        }
        delete PrivateResolveInfo;
        PrivateResolveInfo = 0;
    }
    return Result;
}

// AInternetLink::execResolve
void AInternetLink::execResolve(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Domain);
    P_FINISH;

    ULONG Addr = inet_addr(appToAnsi(*Domain));
    if (Addr == INADDR_NONE) {
        if (appStricmp(*Domain, L"255.255.255.255") != 0)
            PrivateResolveInfo = new (L"InternetLinkResolve") FResolveInfo(*Domain);
        else
            eventResolveFailed();
    } else {
        FIpAddr Result;
        Result.Addr = htonl(Addr);
        Result.Port = 0;
        eventResolved(Result);
    }
}

// AInternetLink::execIpAddrToString
void AInternetLink::execIpAddrToString(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT(FIpAddr, Arg);
    P_FINISH;
    *(FString *)Result = FString::Printf(L"%i.%i.%i.%i:%i", (BYTE)((DWORD)Arg.Addr >> 24),
                                         (BYTE)((DWORD)Arg.Addr >> 16), (BYTE)((DWORD)Arg.Addr >> 8),
                                         (BYTE)Arg.Addr, Arg.Port);
}

// AInternetLink::execStringToIpAddr
void AInternetLink::execStringToIpAddr(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Str);
    P_GET_STRUCT_REF(FIpAddr, IpAddr);
    P_FINISH;

    ULONG Addr = inet_addr(appToAnsi(*Str));
    if (Addr != INADDR_NONE) {
        IpAddr->Addr = htonl(Addr);
        IpAddr->Port = 0;
        *(UBOOL *)Result = 1;
        return;
    }
    *(UBOOL *)Result = 0;
}

// AInternetLink::execGetLastError
void AInternetLink::execGetLastError(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = WSAGetLastError();
}

// AInternetLink::execGetLocalIP
void AInternetLink::execGetLocalIP(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FIpAddr, Arg);
    P_FINISH;

    in_addr LocalAddr;
    GetLocalHostAddress(Stack, LocalAddr);
    Arg->Addr = LocalAddr.S_un.S_addr;
    Arg->Addr = htonl(Arg->Addr);
    Arg->Port = 0;
}

// AInternetLink::execIsDataPending
void AInternetLink::execIsDataPending(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(UBOOL *)Result = DataPending != 0;
}

// AInternetLink::execParseURL
void AInternetLink::execParseURL(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(URL);
    P_GET_STR_REF(Addr);
    P_GET_INT_REF(PortNum);
    P_GET_STR_REF(LevelName);
    P_GET_STR_REF(EntryName);
    P_FINISH;

    FURL TheURL(0, *URL, TRAVEL_Absolute);
    *Addr = TheURL.Host;
    *PortNum = TheURL.Port;
    *LevelName = TheURL.Map;
    *EntryName = TheURL.Portal;
    *(UBOOL *)Result = 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_internet_link(Native *Out)
{
    Escape(GNatives);
    static AInternetLink Link;
    Escape(&Link);
    *Out++ = (Native)&AInternetLink::execResolve;
    *Out++ = (Native)&AInternetLink::execIpAddrToString;
    *Out++ = (Native)&AInternetLink::execStringToIpAddr;
    *Out++ = (Native)&AInternetLink::execGetLastError;
    *Out++ = (Native)&AInternetLink::execGetLocalIP;
    *Out++ = (Native)&AInternetLink::execParseURL;
}

// Never a unit of its own. The body follows retail 0x180480: it fills the record and starts the
// thread that looks the host name up.

// The link reads the functions below as context. Other sources record them.

extern "C" {
__declspec(dllimport) void *__stdcall CreateThread(void *Attributes, DWORD StackSize,
                                                   DWORD (__stdcall *Start)(void *), void *Arg,
                                                   DWORD Flags, DWORD *ThreadId);
__declspec(dllimport) int __stdcall CloseHandle(void *Handle);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
}

void appMemcpy(void *Dest, const void *Src, INT Count);
DWORD __stdcall ResolveThreadEntry(void *Arg);

__declspec(noinline) FResolveInfo::FResolveInfo(const TCHAR *InHostName)
{
    if (!GResolveLock)
        GResolveLock = new FCriticalLock;
    appMemcpy(HostName, appToAnsi(InHostName), wcslen(InHostName) + 1);
    *Error = 0;
    bWorking = 1;
    // The thread's own id lands in the flag that says it is still at work.
    void *Thread = CreateThread(0, 0, ResolveThreadEntry, this, 0, (DWORD *)&bWorking);
    CloseHandle(Thread);
}

void Driver_internet_link_constructor()
{
    static AInternetLink First, Second;
    Escape(&First);
    Escape(&Second);
}
