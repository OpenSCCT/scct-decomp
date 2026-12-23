// versus_ubi_address_map.cpp -- the ubi.com library's map of named addresses, by number

#include "versus_ubi_lobby_servers.h"

// CLobbySrvConnectionList::SetAddress: gives a known number a new name and port.
bool CLobbySrvConnectionList::SetAddress( int ServerId, const char* InAddress,
    unsigned short InPort )
{
    UbiAddressMap::iterator Found = Addresses.find( ServerId );

    if ( Found == Addresses.end() ) {
        return false;
    }
    strncpy( ( *Found ).second.Name, InAddress, 0x80 );
    ( *Found ).second.Name[0x80] = 0;
    ( *Found ).second.Port = InPort;
    return true;
}

// AddAddress: the entry of a number, created when it is new. Its use of the
// map makes the compiler emit the map's members.
LobbyServerAddress& AddAddress( UbiAddressMap& Addresses, const int& Id )
{
    return Addresses[Id];
}

// CountUsers: how many numbers a list holds.
int CountUsers( const ExtAlloc::list<int>& Users )
{
    return Users.size();
}
