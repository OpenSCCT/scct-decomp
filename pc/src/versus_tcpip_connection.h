// versus_tcpip_connection.h -- IpDrv.TcpipConnection, one end of a network game
//
// Class names and sizes come from the retail class registrations; member names are ours unless the
// retail script package has them.
#ifndef VERSUS_TCPIP_CONNECTION_H
#define VERSUS_TCPIP_CONNECTION_H

#include "versus_ipdrv_links.h"

extern FOutputDevice *GError;
double appSeconds();


UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName, DWORD SetFlags,
                              UObject *Template, FOutputDevice *Error, UObject *Ptr,
                              UObject *SubobjectRoot);

// A game address: protocol, host, port, map and options.
class FURL {
public:
    FString Protocol;               // +0x00
    FString Host;                   // +0x0c
    INT     Port;                   // +0x18
    FString Map;                    // +0x1c
    BYTE    unk_28[0x44 - 0x28];

    FURL(const TCHAR *Filename = 0);
    FURL(const FURL &Other);
    ~FURL();
};

// The other two tables an engine player object carries.
class FLogTarget {
public:
    virtual void VirtualSlot0() = 0;
};

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

class UNetDriver;

enum EConnectionState { USOCK_Invalid, USOCK_Closed, USOCK_Pending, USOCK_Open };

// Engine.NetConnection: 0x49e0 bytes.
class UNetConnection : public UObject, public FLogTarget, public FExec {
public:
    BYTE             unk_30[0x6c - 0x30];
    EConnectionState State;         // +0x6c
    FURL             URL;           // +0x70
    BYTE             unk_b4[0xc0 - 0xb4];
    INT              MaxPacket;     // +0xc0
    INT              PacketOverhead;    // +0xc4
    BYTE             unk_c8[0x49e0 - 0xc8];

    UNetConnection(UNetDriver *InDriver, const FURL &InURL);
    virtual ~UNetConnection();
    virtual void VirtualSlot0();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    void InitOut();
};

// IpDrv.TcpipConnection: 0x4a04 bytes.
#pragma pack(push, 4)
class UTcpipConnection : public UNetConnection {
public:
    sockaddr_in   RemoteAddr;       // +0x49e0
    SOCKET        Socket;           // +0x49f0
    UBOOL         OpenedLocally;    // +0x49f4
    FResolveInfo *ResolveInfo;      // +0x49f8
    double        OpenTime;         // +0x49fc

    UTcpipConnection(SOCKET InSocket, UNetDriver *InDriver, sockaddr_in InRemoteAddr,
        EConnectionState InState, UBOOL InOpenedLocally, const FURL &InURL);
    virtual ~UTcpipConnection();
    void *operator new(unsigned int, UObject *Outer, FName Name = NAME_None, DWORD SetFlags = 0);
    void operator delete(void *) {}

    static UClass PrivateStaticClass;
};
#pragma pack(pop)

#endif // VERSUS_TCPIP_CONNECTION_H
