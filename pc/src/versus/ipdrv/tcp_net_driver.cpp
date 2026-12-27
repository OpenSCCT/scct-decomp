// tcp_net_driver.cpp -- IpDrv.TcpNetDriver: joining and hosting a network game
#include "tcp_net_play.h"
#include "ipdrv_net_classes.h"
#include "../object/subsystem_construct.h"

void Escape(void *);

// UTcpNetDriver::InternalConstructor
void UTcpNetDriver::InternalConstructor(void *X)
{
    new ((EInternal *)X) UTcpNetDriver;
}

// UTcpNetDriver::InitConnect: the client's side opens one connection, to the server.
UBOOL UTcpNetDriver::InitConnect(FNetworkNotify *InNotify, FURL &URL, FString &Error)
{
    Notify = InNotify;
    bLan = URL.HasOption(L"LAN");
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
    ServerConnection = new (UObject::GObjTransientPkg) UTcpipConnection(GSpareSockets[SpareSocket], this,
        Addr, USOCK_Pending, 1, URL);
    ServerConnection->CreateChannel(CHTYPE_Control, 1, -1);
    return 1;
}

// UTcpNetDriver::InitListen: the server's side puts its own address into the URL.
UBOOL UTcpNetDriver::InitListen(FNetworkNotify *InNotify, FURL &URL, FString &Error)
{
    Notify = InNotify;
    bLan = URL.HasOption(L"LAN");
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

// UTcpNetDriver::LowLevelDestroy (name inferred from its role)
void UTcpNetDriver::LowLevelDestroy()
{
    if (Socket) {
        closesocket(Socket);
        Socket = 0;
    }
}

// FAKEMATCH: the original is the 245-byte constructor in net/net_driver_lifetime.cpp. NetPart is
// invented. The body lets the link choose the convention of the call.
void NetPart(void *Part);

UNetDriver::UNetDriver()
{
    NetPart(this);
}

// Scaffolding for the link, not part of the units.
typedef void (*FInternalConstructor)(void *X);
FInternalConstructor GDriverConstructor;

void Driver_tcp_net_driver_constructor()
{
    GDriverConstructor = UTcpNetDriver::InternalConstructor;
}

void Driver_net_driver_connect()
{
    static UTcpNetDriver Driver;
    Escape(&Driver);
}
