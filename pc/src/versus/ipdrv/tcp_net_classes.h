// tcp_net_classes.h -- IpDrv.TcpNetDriver and IpDrv.TcpipConnection, play over UDP sockets
#ifndef VERSUS_IPDRV_TCP_NET_CLASSES_H
#define VERSUS_IPDRV_TCP_NET_CLASSES_H

#include "../core/windows_sockets.h"
#include "../net/net_connection.h"
#include "../net/net_driver.h"

class FResolveInfo;

#pragma pack(push, 4)

// 0x52c bytes. The virtual functions are in the table at 0x10bff208.
class UTcpNetDriver : public UNetDriver {
public:
    UTcpNetDriver() {}
    virtual ~UTcpNetDriver();
    virtual void LowLevelDestroy();
    virtual FString LowLevelGetNetworkNumber();
    virtual UBOOL InitConnect(FNetworkNotify *InNotify, FURL &ConnectURL, FString &Error);
    virtual UBOOL InitListen(FNetworkNotify *InNotify, FURL &LocalURL, FString &Error);
    virtual void TickDispatch(FLOAT DeltaTime);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
    void StaticConstructor();

    UBOOL InitBase(UBOOL Connect, FNetworkNotify *InNotify, FURL &URL, FString &Error);
    INT SendTo(const void *Data, INT Count, DWORD Address, _WORD Port, INT Flags);

    UBOOL AllowPlayerPortUnreach;       // 0x51c
    UBOOL LogPortUnreach;
    SOCKET Socket;                      // 0x524
    INT SpareSocket;                    // the index in GSpareSockets, the name is invented
};

// 0x4a04 bytes. The virtual functions are in the table at 0x10bff3c8.
class UTcpipConnection : public UNetConnection {
public:
    UTcpipConnection() {}
    UTcpipConnection(SOCKET InSocket, UNetDriver *InDriver, sockaddr_in InRemoteAddr,
        EConnectionState InState, UBOOL InOpenedLocally, const FURL &InURL);
    virtual ~UTcpipConnection();
    virtual FString LowLevelGetRemoteAddress();
    virtual void LowLevelSend(void *Data, INT Count);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
    void *operator new(unsigned int, UObject *InOuter, FName InName = NAME_None, DWORD Flags = 0);
    void *operator new(unsigned int, void *Mem) { return Mem; }
    void operator delete(void *) {}

    sockaddr_in RemoteAddr;             // 0x49e0
    SOCKET Socket;                      // 0x49f0
    UBOOL OpenedLocally;
    FResolveInfo *ResolveInfo;
    DOUBLE OpenTime;                    // 0x49fc
};

#pragma pack(pop)

#endif // VERSUS_IPDRV_TCP_NET_CLASSES_H
