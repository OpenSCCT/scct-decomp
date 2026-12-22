// versus_ubi_host_address.cpp -- addresses of hosts, and of this one, in the ubi.com library

#include <stdio.h>
#include <string.h>

#include "versus_ubi_host_address.h"

// The ranges no host on the public network has.
AddressRange ReservedRanges[] = {
    AddressRange( "0.0.0.0", 7 ),
    AddressRange( "2.0.0.0", 8 ),
    AddressRange( "5.0.0.0", 8 ),
    AddressRange( "10.0.0.0", 8 ),
    AddressRange( "23.0.0.0", 8 ),
    AddressRange( "27.0.0.0", 8 ),
    AddressRange( "31.0.0.0", 8 ),
    AddressRange( "69.0.0.0", 8 ),
    AddressRange( "70.0.0.0", 7 ),
    AddressRange( "72.0.0.0", 5 ),
    AddressRange( "82.0.0.0", 7 ),
    AddressRange( "84.0.0.0", 6 ),
    AddressRange( "88.0.0.0", 5 ),
    AddressRange( "96.0.0.0", 3 ),
    AddressRange( "127.0.0.0", 8 ),
    AddressRange( "128.0.0.0", 16 ),
    AddressRange( "128.66.0.0", 16 ),
    AddressRange( "169.254.0.0", 16 ),
    AddressRange( "172.16.0.0", 12 ),
    AddressRange( "191.255.0.0", 16 ),
    AddressRange( "192.0.0.0", 19 ),
    AddressRange( "192.0.48.0", 20 ),
    AddressRange( "192.0.64.0", 18 ),
    AddressRange( "192.0.128.0", 17 ),
    AddressRange( "192.168.0.0", 16 ),
    AddressRange( "197.0.0.0", 8 ),
    AddressRange( "201.0.0.0", 8 ),
    AddressRange( "204.152.64.0", 23 ),
    AddressRange( "224.0.0.0", 3 )
};

// The address the sockets are bound to when none is given; 0 is every interface.
unsigned long BoundAddress;

// StartSockets: starts the sockets library and looks up the address to bind to.
bool __stdcall StartSockets( const char* HostName )
{
    WSADATA Data;

    if ( WSAStartup( 2, &Data ) != 0 ) {
        return false;
    }
    if ( HostName != 0 && strcmp( HostName, "" ) != 0 ) {
        hostent* Host = gethostbyname( HostName );

        if ( Host != 0 ) {
            BoundAddress = *(unsigned long*)Host->h_addr_list[0];
            return true;
        }
        return false;
    }
    BoundAddress = 0;
    return true;
}

// ParseAddress: the address a text spells, or 0.
unsigned long __stdcall ParseAddress( const char* Text )
{
    unsigned long Address = inet_addr( Text );

    return Address == -1 ? 0 : Address;
}

// IsInRange: whether an address starts with the same bits as another.
bool __stdcall IsInRange( in_addr Address, AddressRange Range )
{
    unsigned long Mask = 0;

    for ( int i = Range.Bits; i > 0; i-- ) {
        Mask |= 1 << ( 32 - i );
    }
    Mask = htonl( Mask );
    return ( Range.Address & Mask ) == ( Address.s_addr & Mask ) ? true : false;
}

// MakeSocketAddress: fills in a socket address; no address means the one to bind to.
bool __stdcall MakeSocketAddress( unsigned int HostAddress, unsigned short Port,
    sockaddr_in* Address )
{
    memset( Address, 0, sizeof( sockaddr_in ) );
    Address->sin_family = AF_INET;
    Address->sin_port = htons( Port );
    if ( HostAddress == 0 ) {
        HostAddress = BoundAddress;
    }
    Address->sin_addr.s_addr = HostAddress;
    return true;
}
