// address_map.h -- the ubi.com library's map from a number to a named address

#ifndef CAMPAIGN_UBI_ADDRESS_MAP_H
#define CAMPAIGN_UBI_ADDRESS_MAP_H

#include "stl.h"

// LobbyServerAddress: the address of a lobby server, the state of its connection and the rooms that
// use it. It is another type than UbiAddress of the CD key requests, which ends after the port. The
// names are descriptive and invented.
struct LobbyServerAddress {
    char Name[0x81];
    unsigned short Port;
    unsigned char State;                    // CLobbySrvConnectionList::ServerUnknown and the others
    ExtAlloc::list<int> Users;
    int EmptySince;                         // when it was first found without users, or 0
};

typedef ExtAlloc::map<int, LobbyServerAddress, _STL::less<int> > UbiAddressMap;

#endif
