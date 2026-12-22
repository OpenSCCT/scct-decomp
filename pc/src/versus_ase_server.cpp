// versus_ase_server.cpp -- starts and stops the server reporting library
#include "versus_ase_server.h"

// AseStop: closes the socket if the library is running.
void AseStop()
{
    if (GAseRunning)
        closesocket(GAseSocket);
    GAseRunning = 0;
}

// AseStart: the short form, with the default address, query port, game name and key.
int AseStart(int Port, int bHeartbeat, const char *Address)
{
    return AseStart(Port, bHeartbeat, Address, 0, 0, 0, 0);
}
