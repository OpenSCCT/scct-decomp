// versus_net_driver_init.cpp -- how a net driver notes who it works for and whether over a LAN
#include "versus_game_engine_layout.h"

// UNetDriver::InitConnect
UBOOL UNetDriver::InitConnect(FNetworkNotify *InNotify, FURL &URL, FString &Error)
{
    Notify = InNotify;
    bLan = URL.HasOption(L"LAN");
    return 1;
}

// UNetDriver::InitListen
UBOOL UNetDriver::InitListen(FNetworkNotify *InNotify, FURL &URL, FString &Error)
{
    Notify = InNotify;
    bLan = URL.HasOption(L"LAN");
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_NetDriverInit(void *Mem)
{
    Escape(new (Mem) UNetDriver);
}
