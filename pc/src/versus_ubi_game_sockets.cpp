// versus_ubi_game_sockets.cpp -- the table of sockets of the ubi.com library's address service

#include "versus_ubi_config_file.h"

// clGameSocket is a name of the type information; versus_ubi_address_service.h has its members.
class clGameSocket : public virtual ExtAlloc::OverrideAllocOperators {
public:
    ~clGameSocket();
};

class UbiAddressConnection;

typedef clPointerMap<unsigned char, clGameSocket*> UbiGameSocketMap;

// UbiGameSockets: the sockets asked for, by the handle the game knows them by.
class UbiGameSockets : public virtual ExtAlloc::OverrideAllocOperators {
public:
    UbiGameSockets( UbiAddressConnection* InConnection );

    UbiGameSocketMap* Sockets;
    unsigned char LastHandle;
    UbiAddressConnection* Connection;
};

// UbiGameSockets::UbiGameSockets. The map's own functions are emitted with it.
UbiGameSockets::UbiGameSockets( UbiAddressConnection* InConnection )
{
    LastHandle = 0;
    Connection = InConnection;
    Sockets = new UbiGameSocketMap;
}
