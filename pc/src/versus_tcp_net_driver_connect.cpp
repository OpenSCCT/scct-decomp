// versus_tcp_net_driver_connect.cpp -- joining and hosting a network game
#include "versus_tcp_net_play.h"

// UTcpNetDriver::InitConnect: the client's side opens one connection, to the server.
UBOOL UTcpNetDriver::InitConnect(FNetworkNotify *InNotify, FURL &URL, FString &Error)
{
    Notify = InNotify;
    bLanGame = URL.HasOption(L"LAN");
    if (!InitBase(1, InNotify, URL, Error))
        return 0;

    // The connection looks the address up.
    sockaddr_in Addr;
    Addr.sin_family = AF_INET;
    Addr.sin_port = htons(URL.Port);
    Addr.sin_addr.S_un.S_un_b.s_b1 = 0;
    Addr.sin_addr.S_un.S_un_b.s_b2 = 0;
    Addr.sin_addr.S_un.S_un_b.s_b3 = 0;
    Addr.sin_addr.S_un.S_un_b.s_b4 = 0;
    ServerConnection = new (GObjTransientPkg) UTcpipConnection(GSpareSockets[SpareSocket], this,
        Addr, USOCK_Pending, 1, URL);
    ServerConnection->CreateChannel(CHTYPE_Control, 1, -1);
    return 1;
}

// UTcpNetDriver::InitListen: the server's side puts its own address into the URL.
UBOOL UTcpNetDriver::InitListen(FNetworkNotify *InNotify, FURL &URL, FString &Error)
{
    Notify = InNotify;
    bLanGame = URL.HasOption(L"LAN");
    if (!InitBase(0, InNotify, URL, Error))
        return 0;
    URL.Host = AddressText(GListenAddress.sin_addr);
    URL.Port = ntohs(GListenAddress.sin_port);
    return 1;
}

// UTcpNetDriver::LowLevelGetNetworkNumber: the address the driver's socket is bound to.
FString UTcpNetDriver::LowLevelGetNetworkNumber()
{
    if (SpareSocket == -1)
        return AddressText(GListenAddress.sin_addr);
    return AddressText(GSpareAddresses[SpareSocket].sin_addr);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_net_driver_connect()
{
    static UBOOL (UTcpNetDriver::*Connect)(FNetworkNotify *, FURL &, FString &) =
        &UTcpNetDriver::InitConnect;
    static UBOOL (UTcpNetDriver::*Listen)(FNetworkNotify *, FURL &, FString &) =
        &UTcpNetDriver::InitListen;
    static FString (UTcpNetDriver::*Number)() = &UTcpNetDriver::LowLevelGetNetworkNumber;
    Escape(&Connect);
    Escape(&Listen);
    Escape(&Number);
}
