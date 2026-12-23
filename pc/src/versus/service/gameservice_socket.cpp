// gameservice_socket.cpp -- the socket that listens for the game service's packets
//
// Names are ours. The library routines at 0x2b9a80 and 0x2b9e20 close and open one socket.
#include "gameservice.h"

#define PACKET_PORT 8888

int __cdecl AseStart(int Port, int B, int C);
void __cdecl AseStop();

FUbiClient *GReportedClient;             // 0x10c9224c

// StartServerReport: opens the socket for a client.
void StartServerReport(FUbiClient *Client)
{
    GReportedClient = Client;
    AseStart(PACKET_PORT, 1, 0);
}

// StopServerReport: closes the socket.
void StopServerReport()
{
    if (GReportedClient) {
        GReportedClient = 0;
        AseStop();
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Socket(FUbiClient **Clients)
{
    StartServerReport(Clients[3]);
    StopServerReport();
}
