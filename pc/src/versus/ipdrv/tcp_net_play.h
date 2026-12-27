// tcp_net_play.h -- the two ends of a network game: IpDrv's net driver and its connections
//
// Class names and sizes come from the retail class registrations; member names are ours unless the
// retail script package or engine/travel.h has them. Offsets come from the retail code between
// 0x1807c0 and 0x18123e.
#ifndef VERSUS_IPDRV_TCP_NET_PLAY_H
#define VERSUS_IPDRV_TCP_NET_PLAY_H

#include "ipdrv_sockets.h"
#include "../core/memory_operators.h"
#include "../service/blowfish.h"
#include "../ubi/ubi_globals.h"
#include "../core/output_device.h"
#include "../engine/url.h"
#include "tcpip_connection_allocate.h"

enum { SPARE_SOCKET_COUNT = 3 };

extern "C" int __stdcall sendto(SOCKET Socket, const char *Data, int Length, int Flags,
                                const sockaddr *To, int ToLength);

extern UObject       *GObjTransientPkg;
extern sockaddr_in    GSpareAddresses[SPARE_SOCKET_COUNT];
extern sockaddr_in    GListenAddress;

UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName, DWORD SetFlags,
                              UObject *Template, FOutputDevice *Error, UObject *Ptr,
                              UObject *SubobjectRoot);

class FNetworkNotify;
class UChannel;

enum { MAX_PACKET = 0x440 };

// Engine.NetConnection: 0x49e0 bytes.

// IpDrv.TcpipConnection: 0x4a04 bytes.
#pragma pack(push, 4)
#pragma pack(pop)

#endif // VERSUS_TCP_NET_PLAY_H
