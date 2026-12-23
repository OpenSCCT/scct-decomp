// versus_ubi_lobby_servers_constructor.cpp -- the ubi.com library: the list of lobby servers starts

#include <string.h>

#include "versus_ubi_lobby_servers.h"

// CLobbySrvConnectionList::CLobbySrvConnectionList: no servers, no messages and no user yet.
CLobbySrvConnectionList::CLobbySrvConnectionList( CConnection* InRouter )
{
    Router = InRouter;
    bClosing = false;
    memset( UserName, 0, sizeof( UserName ) );
    memset( Password, 0, sizeof( Password ) );
    memset( Version, 0, sizeof( Version ) );
    EmptyTime = 0;
}
