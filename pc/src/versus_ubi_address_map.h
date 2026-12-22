// versus_ubi_address_map.h -- the ubi.com library's map from a number to a named address

#ifndef VERSUS_UBI_ADDRESS_MAP_H
#define VERSUS_UBI_ADDRESS_MAP_H

#include "versus_ubi_stl.h"

// guess: a host name with its port, and the numbers of what uses it. The names are
// descriptive and invented.
struct UbiAddress {
    char Name[0x81];
    unsigned short Port;
    unsigned char unk_84;
    ExtAlloc::list<int> Users;
    int unk_90;
};

typedef ExtAlloc::map<int, UbiAddress, _STL::less<int> > UbiAddressMap;

// The object that owns the map; not identified.
class UbiAddressOwner {
public:
    bool SetAddress( int Id, const char* Name, unsigned short Port );
    UbiAddress& AddAddress( const int& Id );

    unsigned char unk_0[0xac];
    UbiAddressMap Addresses;
};

#endif
