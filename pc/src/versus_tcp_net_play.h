// versus_tcp_net_play.h -- the two ends of a network game: IpDrv's net driver and its connections
//
// Class names and sizes come from the retail class registrations; member names are ours unless the
// retail script package or versus_travel.h has them. Offsets come from the retail code between
// 0x1807c0 and 0x18123e.
#ifndef VERSUS_TCP_NET_PLAY_H
#define VERSUS_TCP_NET_PLAY_H

#include "versus_ipdrv_links.h"
#include "versus_blowfish.h"

enum { SPARE_SOCKET_COUNT = 3 };

extern "C" int __stdcall sendto(SOCKET Socket, const char *Data, int Length, int Flags,
                                const sockaddr *To, int ToLength);

extern FOutputDevice *GError;
extern UObject       *GObjTransientPkg;
extern SOCKET         GSpareSockets[SPARE_SOCKET_COUNT];
extern sockaddr_in    GSpareAddresses[SPARE_SOCKET_COUNT];
extern sockaddr_in    GListenAddress;

UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName, DWORD SetFlags,
                              UObject *Template, FOutputDevice *Error, UObject *Ptr,
                              UObject *SubobjectRoot);

class FNetworkNotify;
class UNetDriver;
class UChannel;

// A game address: protocol, host, port, map and options.
class FURL {
public:
    FString         Protocol;       // +0x00
    FString         Host;           // +0x0c
    INT             Port;           // +0x18
    FString         Map;            // +0x1c
    TArray<FString> Op;             // +0x28
    FString         Portal;         // +0x34
    INT             Valid;          // +0x40

    UBOOL HasOption(const TCHAR *Test) const;
};

enum EConnectionState { USOCK_Invalid, USOCK_Closed, USOCK_Pending, USOCK_Open };
enum EChannelType { CHTYPE_None, CHTYPE_Control };

enum { MAX_PACKET = 0x440 };

// Engine.NetConnection: 0x49e0 bytes.
class UNetConnection : public UObject {
public:
    BYTE             unk_28[0x68 - 0x28];
    UNetDriver      *Driver;        // +0x68
    EConnectionState State;         // +0x6c
    BYTE             unk_70[0x20c - 0x70];
    INT              BytesSent;     // +0x20c
    BYTE             unk_210[0x2714 - 0x210];
    FBlowfish        Ciphers[2];    // +0x2714
    BYTE             CipherKeys[2]; // +0x47a4
    BYTE             unk_47a6[0x47ac - 0x47a6];
    INT              CurrentCipher; // +0x47ac
    BYTE             unk_47b0[0x47bc - 0x47b0];
    INT              VoiceCount;    // +0x47bc
    BYTE             VoiceData[0x220];  // +0x47c0: sounds, each after a byte with its size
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
    void *operator new(unsigned int Size, UObject *Outer, FName Name = NAME_None,
                       DWORD SetFlags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, Outer, Name, SetFlags, 0, GError, 0, 0);
    }
    void operator delete(void *) {}
    UChannel *CreateChannel(EChannelType Type, UBOOL bOpenedLocally, INT ChannelIndex);

    FString LowLevelGetRemoteAddress();
    void LowLevelSend(void *Data, INT Count);

    static UClass PrivateStaticClass;
};
#pragma pack(pop)

// Engine.NetDriver.
class UNetDriver : public UObject {
public:
    BYTE              unk_28[0x38 - 0x28];
    UTcpipConnection *ServerConnection; // +0x38
    FNetworkNotify   *Notify;           // +0x3c
    BYTE              unk_40[0xfc - 0x40];
    UBOOL             bLanGame;         // +0xfc: the address had the option "LAN"
    BYTE              unk_100[0x524 - 0x100];
};

// IpDrv.TcpNetDriver.
class UTcpNetDriver : public UNetDriver {
public:
    SOCKET Socket;                  // +0x524
    INT    SpareSocket;             // +0x528: an index into GSpareSockets, or -1

    UBOOL InitBase(UBOOL Connect, FNetworkNotify *InNotify, FURL &URL, FString &Error);

    FString LowLevelGetNetworkNumber();
    UBOOL InitConnect(FNetworkNotify *InNotify, FURL &URL, FString &Error);
    UBOOL InitListen(FNetworkNotify *InNotify, FURL &URL, FString &Error);
};

#endif // VERSUS_TCP_NET_PLAY_H
