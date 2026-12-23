// versus_internet_link_natives.cpp -- the script natives of IpDrv.InternetLink
#include "versus_ipdrv_links.h"

// AInternetLink::Tick: reports the host name lookup once its thread is done.
INT AInternetLink::Tick(FLOAT DeltaTime, ELevelTick TickType)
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
}

// AInternetLink::execIsDataPending
void AInternetLink::execIsDataPending(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(UBOOL *)Result = DataPending != 0;
}
