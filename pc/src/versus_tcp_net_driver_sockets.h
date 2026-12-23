// versus_tcp_net_driver_sockets.h -- the sockets of IpDrv.TcpNetDriver
//
// Offsets come from the retail code at 0x1812d0. The names of the globals and of the last member
// are ours.
#pragma once
#include "versus_ipdrv_sockets.h"
#include "versus_core_globals.h"
#include "versus_core_output_device.h"

enum { SPARE_SOCKET_COUNT = 3 };

extern SOCKET GSpareSockets[SPARE_SOCKET_COUNT];
extern sockaddr_in GSpareAddresses[SPARE_SOCKET_COUNT];
extern INT GNextSpareSocket;
extern sockaddr_in GListenAddress;

const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);
void Escape(void *);

class FNetworkNotify;

class FURL {
public:
    FString Protocol;
    FString Host;
    INT     Port;                   // +0x18
};

class UNetDriver : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();

    BYTE unk_28[0x4fc];
};

class UTcpNetDriver : public UNetDriver {
public:
    SOCKET Socket;                  // +0x524
    INT    SpareSocket;             // +0x528: an index into GSpareSockets, or -1

    UBOOL InitBase(UBOOL Connect, FNetworkNotify *InNotify, FURL &URL, FString &Error);
};
