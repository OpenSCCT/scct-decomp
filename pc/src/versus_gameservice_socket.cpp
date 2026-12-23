// versus_gameservice_socket.cpp -- the socket that listens for the game service's packets
//
// Names are ours. The library routines at 0x2b9a80 and 0x2b9e20 close and open one socket.
#include "versus_gameservice.h"

#define PACKET_PORT 8888

int __cdecl UnkFunc_10bb9e20(int Port, int B, int C);
void __cdecl UnkFunc_10bb9a80();

FUbiClient *GSocketClient;               // 0x10c9224c

// UnkFunc_10a70880: opens the socket for a client.
void UnkFunc_10a70880(FUbiClient *Client)
{
    GSocketClient = Client;
    UnkFunc_10bb9e20(PACKET_PORT, 1, 0);
}

// UnkFunc_10a708a0: closes the socket.
void UnkFunc_10a708a0()
{
    if (GSocketClient) {
        GSocketClient = 0;
        UnkFunc_10bb9a80();
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Socket(FUbiClient **Clients)
{
    UnkFunc_10a70880(Clients[3]);
    UnkFunc_10a708a0();
}
