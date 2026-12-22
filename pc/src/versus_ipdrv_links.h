// versus_ipdrv_links.h -- the script classes IpDrv.InternetLink and IpDrv.TcpLink
//
// Member names and offsets come from the retail script package; the event names from the retail
// name table.
#ifndef VERSUS_IPDRV_LINKS_H
#define VERSUS_IPDRV_LINKS_H

#include "versus_ipdrv_sockets.h"
#include "versus_malloc.h"

// Hardcoded script event names, by their index in the global name table.
enum {
    NAME_ResolveFailed = 0xaf3e,
    NAME_Resolved = 0xaf3d
};

// The script function lookup every object has.
class UScriptObject : public UObject {
public:
    UFunction *FindFunctionChecked(FName InName, UBOOL bGlobal = 0);
};

enum ELevelTick {
    LEVELTICK_All = 2
};

const ULONG INADDR_NONE = 0xffffffff;

class ULevel;

// Engine.Actor, as far as the links use it.
class AActor : public UScriptObject {
public:
    virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual INT Tick(FLOAT DeltaTime, ELevelTick TickType);     // +0x50

    BYTE unk_28[0x2d0];
};

struct FIpAddr {
    INT Addr;
    INT Port;
};

// A host name being resolved by a thread of its own; 0x308 bytes.
class FResolveInfo {
public:
    in_addr Addr;                   // +0x00
    INT     bWorking;               // +0x04
    char    HostName[0x100];        // +0x08
    TCHAR   Error[0x100];           // +0x108

    FResolveInfo(const TCHAR *InHostName);
    UBOOL Resolved() const { return bWorking == 0; }
    const TCHAR *GetError() const { return *Error ? Error : 0; }
};

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

inline void *operator new(unsigned int Size)
{
    return GMalloc->Malloc(Size, L"new");
}

inline void operator delete(void *Ptr)
{
    GMalloc->Free(Ptr);
}

class AInternetLink : public AActor {
public:
    BYTE          LinkMode;         // +0x2f8
    SOCKET        Socket;           // +0x2fc
    INT           Port;             // +0x300
    SOCKET        RemoteSocket;     // +0x304
    FResolveInfo *PrivateResolveInfo;   // +0x308
    INT           DataPending;      // +0x30c
    BYTE          ReceiveMode;      // +0x310

    SOCKET &GetSocket() { return Socket; }

    virtual INT Tick(FLOAT DeltaTime, ELevelTick TickType);

    DECLARE_NATIVE(execParseURL)
    DECLARE_NATIVE(execResolve)
    DECLARE_NATIVE(execGetLastError)
    DECLARE_NATIVE(execIpAddrToString)
    DECLARE_NATIVE(execStringToIpAddr)
    DECLARE_NATIVE(execGetLocalIP)

    void eventResolved(FIpAddr Addr)
    {
        struct {
            FIpAddr Addr;
        } Parms;
        Parms.Addr = Addr;
        ProcessEvent(FindFunctionChecked((EName)NAME_Resolved), &Parms, 0);
    }
    void eventResolveFailed()
    {
        ProcessEvent(FindFunctionChecked((EName)NAME_ResolveFailed), 0, 0);
    }
};

#endif // VERSUS_IPDRV_LINKS_H
