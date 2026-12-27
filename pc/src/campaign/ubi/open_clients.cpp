// open_clients.cpp -- the ubi.com library: making and freeing the clients of the program
#include "clients.h"

// OpenClients: makes the clients of the program.
bool OpenClients()
{
    UbiClients* Created = new UbiClients;

    Clients = Created;
    return true;
}

// CloseClients
bool CloseClients()
{
    if ( Clients != 0 ) {
        delete Clients;
        Clients = 0;
    }
    return true;
}
