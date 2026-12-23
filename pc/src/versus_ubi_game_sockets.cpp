// versus_ubi_game_sockets.cpp -- the table of sockets of the ubi.com library's address service

#include "versus_ubi_address_service.h"

// UbiGameSockets::UbiGameSockets. The map's own functions are emitted with it.
UbiGameSockets::UbiGameSockets( UbiAddressConnection* InConnection )
{
    LastHandle = 0;
    Connection = InConnection;
    Sockets = new UbiGameSocketMap;
}

// UbiGameSockets::~UbiGameSockets
UbiGameSockets::~UbiGameSockets()
{
    delete Sockets;
}
