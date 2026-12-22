// versus_ubi_socket_start.cpp -- starting the sockets of the ubi.com library, and its addresses

#include <string.h>

#include "versus_ubi_host_address.h"

enum { SOCKETS_VERSION = 2 };
enum { INADDR_NONE = 0xffffffff };

// The address of the host StartSockets was given, 0 when it was given none. The name is invented.
extern unsigned long GHostAddress;

// StartSockets: starts Windows sockets and looks up the address of this host.
bool __stdcall StartSockets( const char* HostName )
{
    WSADATA Data;

    if ( WSAStartup( SOCKETS_VERSION, &Data ) != 0 ) {
        return false;
    }
    if ( HostName != 0 && strcmp( HostName, "" ) != 0 ) {
        hostent* Host = gethostbyname( HostName );

        if ( Host != 0 ) {
            GHostAddress = *(unsigned long*)Host->h_addr_list[0];
            return true;
        }
    } else {
        GHostAddress = 0;
        return true;
    }
    return false;
}

// ParseAddress: the address a text spells, 0 when it spells none.
unsigned long __stdcall ParseAddress( const char* Text )
{
    unsigned long Address = inet_addr( Text );

    return Address != INADDR_NONE ? Address : 0;
}

// MakeSocketAddress: fills in a socket address; the address of this host stands in for none.
bool __stdcall MakeSocketAddress( unsigned int HostAddress, unsigned short Port,
    sockaddr_in* Address )
{
    memset( Address, 0, sizeof( *Address ) );
    Address->sin_family = AF_INET;
    Address->sin_port = htons( Port );
    Address->sin_addr.s_addr = HostAddress != 0 ? HostAddress : GHostAddress;
    return true;
}
