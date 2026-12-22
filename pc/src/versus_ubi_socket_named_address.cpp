// versus_ubi_socket_named_address.cpp -- socket addresses made from a host name, and sending to one
//
// The three functions share a file because the compiler uses what it knows of the first two in
// the callers. The names of the functions are invented; those of Windows sockets are public.

#include <string.h>

#include "versus_ubi_host_address.h"

extern unsigned long BoundAddress;              // where sockets are bound when no host is named

// GetAddressFamily: the address family of a version of the internet protocol.
// guess: both known versions use the family of version 4.
void __stdcall GetAddressFamily( char Version, char* Family )
{
    if ( Version > 0 && Version <= 2 ) {
        *Family = AF_INET;
    }
}

// NewSocketAddress: makes a socket address for a host, or for this one when none is named.
bool __stdcall NewSocketAddress( char Version, const char* HostName, unsigned short Port,
    sockaddr_in** Address, int* Size )
{
    GetAddressFamily( Version, &Version );
    if ( HostName == 0 ) {
        *Size = sizeof( sockaddr_in );
        *Address = (sockaddr_in*)UbiAllocate( sizeof( sockaddr_in ) );
        memset( *Address, 0, sizeof( sockaddr_in ) );
        ( *Address )->sin_addr.s_addr = BoundAddress;
        ( *Address )->sin_family = Version;
        ( *Address )->sin_port = htons( Port );
        return true;
    }
    *Size = sizeof( sockaddr_in );
    *Address = (sockaddr_in*)UbiAllocate( sizeof( sockaddr_in ) );
    memset( *Address, 0, sizeof( sockaddr_in ) );
    ( *Address )->sin_family = Version;
    ( *Address )->sin_port = htons( Port );

    hostent* Host = gethostbyname( HostName );

    if ( Host != 0 ) {
        ( *Address )->sin_addr.s_addr = *(unsigned long*)Host->h_addr_list[0];
        return true;
    }
    UbiRelease( *Address );
    return false;
}

// UbiSocket::SendTo
int UbiSocket::SendTo( const char* Data, int Size, const char* Name, unsigned short Port )
{
    sockaddr_in* Peer = 0;
    int PeerSize;
    int Sent;

    if ( NewSocketAddress( SocketKind, Name, Port, &Peer, &PeerSize ) ) {
        Sent = sendto( Handle, Data, Size, 0, (sockaddr*)Peer, PeerSize );
        if ( Sent == SOCKET_ERROR ) {
            UbiRelease( Peer );
            Error = WSAGetLastError();
        } else {
            UbiRelease( Peer );
            Error = 0;
        }
    } else {
        Error = WSAGetLastError();
        Sent = SOCKET_ERROR;
    }
    return Sent;
}
