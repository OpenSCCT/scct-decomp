// versus_ubi_address_map.cpp -- the ubi.com library's map of named addresses, by number

#include "versus_ubi_address_map.h"

extern "C" char* __cdecl strncpy( char* Target, const char* Source, size_t Size );

// UbiAddressOwner::SetAddress: gives a known number a new name and port.
bool UbiAddressOwner::SetAddress( int Id, const char* Name, unsigned short Port )
{
    UbiAddressMap::iterator Found = Addresses.find( Id );

    if ( Found == Addresses.end() ) {
        return false;
    }
    strncpy( ( *Found ).second.Name, Name, 0x80 );
    ( *Found ).second.Name[0x80] = 0;
    ( *Found ).second.Port = Port;
    return true;
}

// UbiAddressOwner::AddAddress: the entry of a number, created when it is new. Its use of the
// map makes the compiler emit the map's members.
UbiAddress& UbiAddressOwner::AddAddress( const int& Id )
{
    return Addresses[Id];
}

// CountUsers: how many numbers a list holds.
int CountUsers( const ExtAlloc::list<int>& Users )
{
    return Users.size();
}
