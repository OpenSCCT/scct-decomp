// lobby_servers_destructor.cpp -- the ubi.com library: the list of lobby servers ends

#include "lobby_servers.h"

// CLobbySrvConnectionList::~CLobbySrvConnectionList: drops the waiting messages, then the
// connections.
CLobbySrvConnectionList::~CLobbySrvConnectionList()
{
    ClearSent();
    ClearReceived();
    RemoveAll();
}
