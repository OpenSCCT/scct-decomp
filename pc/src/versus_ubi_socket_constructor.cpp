// versus_ubi_socket_constructor.cpp -- a new socket of the ubi.com library, and looking up a host

#include <string.h>

#include "versus_ubi_host_address.h"

// UbiSocket::UbiSocket
UbiSocket::UbiSocket()
    : Handle( INVALID_SOCKET )
    , Error( 0 )
    , SocketKind( None )
{
}

// ResolveAddress: looks up the address of a host, which may be written as an address.
bool __stdcall ResolveAddress( const char* HostName, unsigned int* Address )
{
    hostent* Host = gethostbyname( HostName );

    if ( Host != 0 ) {
        char Text[129];
        in_addr Found;

        Found.s_addr = *(unsigned long*)Host->h_addr_list[0];
        strncpy( Text, inet_ntoa( Found ), sizeof( Text ) );
        *Address = inet_addr( Text );
        return true;
    }
    *Address = inet_addr( HostName );
    return *Address != -1 ? true : false;
}
