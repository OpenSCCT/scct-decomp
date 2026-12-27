// tcp_net_driver_sockets.h -- the sockets of IpDrv.TcpNetDriver
//
// Offsets come from the retail code at 0x1812d0. The names of the globals and of the last member
// are ours.
#pragma once
#include "ipdrv_sockets.h"
#include "../core/core_globals.h"
#include "../core/output_device.h"
#include "../engine/url.h"
#include "tcp_net_classes.h"

enum { SPARE_SOCKET_COUNT = 3 };

extern SOCKET GSpareSockets[SPARE_SOCKET_COUNT];
extern sockaddr_in GSpareAddresses[SPARE_SOCKET_COUNT];
extern INT GNextSpareSocket;
extern sockaddr_in GListenAddress;

const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);
void Escape(void *);

class FNetworkNotify;
