// socket_wrapper.cpp -- the socket wrapper of the ubi.com online library

#include "socket.h"
#include <string.h>
#include "statics.h"
#include <stdio.h>

#include "empty_text.h"
#include "host_address.h"

extern "C" __declspec( dllimport ) void __stdcall Sleep( unsigned long Milliseconds );

// The ranges no host on the public network has.
static AddressRange ReservedRanges[] = {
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

enum { LoopbackAddress = 0x100007f };           // 127.0.0.1 in network order

// SleepMicroseconds
bool __stdcall SleepMicroseconds( int Microseconds )
{
    Sleep( Microseconds / 1000 );
    return true;
}

// IsLocalAddress: whether a text is the address of one of this host's interfaces.
bool __stdcall IsLocalAddress( const char* Address )
{
    char Local[0x81];
    char Netmask[0x81];
    int i = 0;

    while ( GetLocalAddress( Local, Netmask, 2, i++ ) ) {
        if ( strcmp( Address, Local ) == 0 ) {
            return true;
        }
    }
    return false;
}

// GetLocalAddress: writes the address and the mask of one of this host's interfaces.
// Kind picks interfaces with a reserved or a public address; Index counts the matching ones.
// guess: the source stepped the counter by hand on both ways round the loop.
bool __stdcall GetLocalAddress( char* Address, char* Netmask, int Kind, int Index )
{
    bool bFound = true;
    INTERFACE_INFO Interfaces[32];
    in_addr Local;
    in_addr Mask;
    SOCKET Socket = socket( AF_INET, SOCK_DGRAM, 0 );

    if ( Socket == INVALID_SOCKET ) {
        return false;
    }

    unsigned long Bytes = 0;

    if ( WSAIoctl( Socket, SIO_GET_INTERFACE_LIST, 0, 0, Interfaces, sizeof( Interfaces ), &Bytes,
            0, 0 ) == 0 ) {
        int Count = Bytes / sizeof( INTERFACE_INFO );
        int i = 0;

        while ( i < Count ) {
            Local = Interfaces[i].iiAddress.AddressIn.sin_addr;
            Mask = Interfaces[i].iiNetmask.AddressIn.sin_addr;
            if ( Local.s_addr != LoopbackAddress && Local.s_addr != 0 ) {
                bool bReserved = false;

                for ( int j = 0; j < sizeof( ReservedRanges ) / sizeof( ReservedRanges[0] ); j++ ) {
                    if ( IsInRange( Local, ReservedRanges[j] ) ) {
                        bReserved = true;
                        break;
                    }
                }
                switch ( Kind ) {
                case ReservedAddress:
                    if ( bReserved != true ) {
                        goto Next;
                    }
                    break;
                case PublicAddress:
                    if ( bReserved != false ) {
                        goto Next;
                    }
                    break;
                }
                if ( Index == 0 ) {
                    break;
                }
                Index--;
                i++;
                continue;
            }
        Next:
            i++;
        }
        if ( i >= Count ) {
            bFound = false;
        }
    } else {
        bFound = false;
    }
    closesocket( Socket );
    if ( bFound ) {
        const unsigned char* Part = (const unsigned char*)&Local;
        const unsigned char* MaskPart = (const unsigned char*)&Mask;

        sprintf( Address, "%d.%d.%d.%d", Part[0], Part[1], Part[2], Part[3] );
        sprintf( Netmask, "%d.%d.%d.%d", MaskPart[0], MaskPart[1], MaskPart[2], MaskPart[3] );
        return true;
    }
    return false;
}

enum { SOCKETS_VERSION = 2 };
enum { INADDR_NONE = 0xffffffff };

// The address of the host StartSockets was given, 0 when it was given none. The name is invented.

// SetConnectTimeout: how many seconds a connection may take.
bool __stdcall SetConnectTimeout( int Seconds )
{
    GConnectTimeout = Seconds;
    return true;
}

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

// StopSockets
bool __stdcall StopSockets()
{
    WSACleanup();
    return true;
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

// The three functions share a file because the compiler uses what it knows of the first two in
// the callers. The names of the functions are invented; those of Windows sockets are public.

// MakeBroadcastAddress: the address that reaches every host of a network. A part of the mask that is
// inverted to nothing keeps the part of the address.
bool __stdcall MakeBroadcastAddress( const char* Address, const char* Mask, char* Broadcast )
{
    char AddressParts[4][4];
    char Parts[4][4];
    char MaskParts[4][4];
    char MaskText[129];
    char AddressText[129];
    unsigned long Hosts;
    unsigned char* HostBytes = (unsigned char*)&Hosts;
    char* Part;
    int i;

    strncpy( AddressText, Address, sizeof( AddressText ) );
    inet_addr( Address );
    Hosts = inet_addr( Mask );
    strcpy( Broadcast, GUbiEmptyText );
    Hosts = ~Hosts;
    sprintf( MaskText, "%d.%d.%d.%d", HostBytes[0], HostBytes[1], HostBytes[2],
        HostBytes[3] );
    Part = strtok( MaskText, "." );
    strncpy( MaskParts[0], Part, 4 );
    i = 1;
    while ( Part != 0 ) {
        strncpy( MaskParts[i++], Part, 4 );
        Part = strtok( 0, "." );
    }
    Part = strtok( AddressText, "." );
    strncpy( AddressParts[0], Part, 4 );
    i = 1;
    while ( Part != 0 ) {
        strncpy( AddressParts[i++], Part, 4 );
        Part = strtok( 0, "." );
    }
    for ( i = 0; i < 4; i++ ) {
        if ( strcmp( MaskParts[i + 1], "0" ) == 0 ) {
            strncpy( Parts[i + 1], AddressParts[i + 1], 4 );
        } else {
            strncpy( Parts[i + 1], MaskParts[i + 1], 4 );
        }
    }
    for ( i = 1; i <= 3; i++ ) {
        strncat( Broadcast, Parts[i], 4 );
        strncat( Broadcast, ".", 1 );
    }
    strncat( Broadcast, "255", 3 );
    return true;
}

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
        ( *Address )->sin_addr.s_addr = GHostAddress;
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

// UbiSocket::UbiSocket
UbiSocket::UbiSocket()
    : Handle( INVALID_SOCKET )
    , Error( 0 )
    , SocketKind( None )
{
}

// UbiSocket::UbiSocket: takes over a socket that is open.
UbiSocket::UbiSocket( SOCKET InHandle, char InKind )
    : Handle( InHandle )
    , Error( 0 )
    , SocketKind( InKind )
{
}

// UbiSocket::~UbiSocket: leaves the socket open.
UbiSocket::~UbiSocket()
{
}

// WriteAddress: writes an address as a text; never says that it did.
bool __stdcall WriteAddress( in_addr Address, char* Text )
{
    strncpy( Text, inet_ntoa( Address ), 0x81 );
    return false;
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

// guess: fills in a socket address. Recorded by address.
bool __stdcall MakeSocketAddress( unsigned int HostAddress, unsigned short Port,
    sockaddr_in* Address );

// UbiSocket::CreateStream
bool UbiSocket::CreateStream()
{
    Handle = socket( AF_INET, SOCK_STREAM, 0 );
    if ( Handle == INVALID_SOCKET ) {
        Error = WSAGetLastError();
        return false;
    }
    Error = 0;
    SocketKind = Stream;
    return true;
}

// UbiSocket::CreateDatagram
bool UbiSocket::CreateDatagram()
{
    Handle = socket( AF_INET, SOCK_DGRAM, 0 );
    if ( Handle == INVALID_SOCKET ) {
        Error = WSAGetLastError();
        return false;
    }
    Error = 0;
    SocketKind = Datagram;
    return true;
}

// UbiSocket::CreateLocal
bool UbiSocket::CreateLocal()
{
    Handle = socket( AF_UNIX, SOCK_STREAM, 0 );
    if ( Handle == INVALID_SOCKET ) {
        Error = WSAGetLastError();
        return false;
    }
    Error = 0;
    SocketKind = Local;
    return true;
}

// UbiSocket::Bind
bool UbiSocket::Bind( const char* Name, unsigned short Port )
{
    sockaddr_in* Local;
    int LocalSize;

    if ( NewSocketAddress( SocketKind, Name, Port, &Local, &LocalSize ) ) {
        if ( bind( Handle, (sockaddr*)Local, LocalSize ) == SOCKET_ERROR ) {
            UbiRelease( Local );
        } else {
            UbiRelease( Local );
            Error = 0;
            return true;
        }
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::Bind
bool UbiSocket::Bind( unsigned int Address, unsigned short Port )
{
    sockaddr_in Local;

    if ( MakeSocketAddress( Address, Port, &Local ) ) {
        if ( bind( Handle, (sockaddr*)&Local, sizeof( Local ) ) != SOCKET_ERROR ) {
            Error = 0;
            return true;
        }
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::Listen
bool UbiSocket::Listen()
{
    if ( listen( Handle, SOMAXCONN ) == SOCKET_ERROR ) {
        Error = WSAGetLastError();
        return false;
    }
    Error = 0;
    return true;
}

// UbiSocket::Accept: makes the socket of a new connection.
bool UbiSocket::Accept( UbiSocket** Accepted )
{
    sockaddr_in Peer;
    int PeerSize = sizeof( Peer );
    SOCKET NewHandle = accept( Handle, (sockaddr*)&Peer, &PeerSize );

    if ( NewHandle != INVALID_SOCKET ) {
        *Accepted = new UbiSocket( NewHandle, SocketKind );
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::Connect: waits for a socket that does not block until the connection stands.
bool UbiSocket::Connect( const char* Host, unsigned short Port )
{
    sockaddr_in* Peer = 0;
    int PeerSize;

    if ( NewSocketAddress( SocketKind, Host, Port, &Peer, &PeerSize ) ) {
        if ( connect( Handle, (sockaddr*)Peer, PeerSize ) != 0 ) {
            Error = WSAGetLastError();
            if ( Error == WSAEWOULDBLOCK ) {
                fd_set Writable;
                timeval Timeout;

                Writable.fd_count = 1;
                Writable.fd_array[0] = Handle;
                Timeout.tv_sec = GConnectTimeout;
                Timeout.tv_usec = 0;
                if ( select( 64, 0, &Writable, 0, &Timeout ) == 1
                    && __WSAFDIsSet( Handle, &Writable ) ) {
                    char bFailed;
                    int Size = sizeof( int );

                    getsockopt( Handle, SOL_SOCKET, SO_ERROR, &bFailed, &Size );
                    if ( !bFailed ) {
                        UbiRelease( Peer );
                        Error = 0;
                        return true;
                    }
                    UbiRelease( Peer );
                    Error = WSAGetLastError();
                    return false;
                }
                UbiRelease( Peer );
                Error = WSAGetLastError();
                return false;
            }
            UbiRelease( Peer );
            return false;
        }
        UbiRelease( Peer );
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::Connect: waits for a socket that does not block until the connection stands.
bool UbiSocket::Connect( unsigned int Address, unsigned short Port )
{
    sockaddr_in Peer;

    if ( MakeSocketAddress( Address, Port, &Peer ) ) {
        if ( connect( Handle, (sockaddr*)&Peer, sizeof( Peer ) ) != 0 ) {
            Error = WSAGetLastError();
            if ( Error != WSAEWOULDBLOCK ) {
                return false;
            }

            fd_set Writable;
            timeval Timeout;

            Writable.fd_count = 1;
            Writable.fd_array[0] = Handle;
            Timeout.tv_sec = GConnectTimeout;
            Timeout.tv_usec = 0;
            if ( select( 64, 0, &Writable, 0, &Timeout ) == 1
                && __WSAFDIsSet( Handle, &Writable ) ) {
                char bFailed;
                int Size = sizeof( int );

                getsockopt( Handle, SOL_SOCKET, SO_ERROR, &bFailed, &Size );
                if ( !bFailed ) {
                    Error = 0;
                    return true;
                }
            }
            Error = WSAGetLastError();
            return false;
        }
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::Send
int UbiSocket::Send( const char* Data, int Size )
{
    int Sent = send( Handle, Data, Size, 0 );
    if ( Sent == SOCKET_ERROR ) {
        Error = WSAGetLastError();
        return -1;
    }
    Error = 0;
    return Sent;
}

// UbiSocket::SendTo
int UbiSocket::SendTo( const char* Data, int Size, unsigned int Address, unsigned short Port )
{
    sockaddr_in Peer;
    int Sent;

    if ( MakeSocketAddress( Address, Port, &Peer ) ) {
        Sent = sendto( Handle, Data, Size, 0, (sockaddr*)&Peer, sizeof( Peer ) );
        if ( Sent == SOCKET_ERROR ) {
            Error = WSAGetLastError();
        } else {
            Error = 0;
        }
    } else {
        Error = WSAGetLastError();
        Sent = SOCKET_ERROR;
    }
    return Sent;
}

// UbiSocket::Receive: nothing waiting is no error, a closed connection is.
int UbiSocket::Receive( char* Data, int Size )
{
    int Received = recv( Handle, Data, Size, 0 );
    if ( Received == SOCKET_ERROR ) {
        Error = WSAGetLastError();
        if ( Error == WSAEWOULDBLOCK ) {
            Error = 0;
            return 0;
        }
    } else if ( Received == 0 ) {
        Error = -1;
    } else {
        Error = 0;
        return Received;
    }
    return -1;
}

// UbiSocket::ReceiveFrom: doubles the buffer until the waiting datagram fits.
int UbiSocket::ReceiveFrom( char** Data, int Size, char* AddressText, unsigned short* Port )
{
    sockaddr_in Peer;
    int PeerSize = sizeof( Peer );
    int Tries = 0;
    int Received = recvfrom( Handle, *Data, Size, MSG_PEEK, (sockaddr*)&Peer, &PeerSize );

    if ( Received == SOCKET_ERROR ) {
        Error = WSAGetLastError();
        while ( Error == WSAEMSGSIZE && Tries < 25 ) {
            Tries++;
            Size *= 2;
            if ( *Data ) {
                UbiRelease( *Data );
            }
            *Data = (char*)UbiAllocate( Size );
            Received = recvfrom( Handle, *Data, Size, MSG_PEEK, (sockaddr*)&Peer, &PeerSize );
            if ( Received != SOCKET_ERROR ) {
                Received = recvfrom( Handle, *Data, Size, 0, (sockaddr*)&Peer, &PeerSize );
                strncpy( AddressText, inet_ntoa( Peer.sin_addr ), 0x81 );
                *Port = ntohs( Peer.sin_port );
                Error = 0;
                return Received;
            }
            Error = WSAGetLastError();
        }
        if ( Error == WSAEWOULDBLOCK ) {
            Error = 0;
            return 0;
        }
        return -1;
    }
    Received = recvfrom( Handle, *Data, Size, 0, (sockaddr*)&Peer, &PeerSize );
    strncpy( AddressText, inet_ntoa( Peer.sin_addr ), 0x81 );
    *Port = ntohs( Peer.sin_port );
    Error = 0;
    return Received;
}

// UbiSocket::ReceiveFrom: doubles the buffer until the waiting datagram fits.
int UbiSocket::ReceiveFrom( char** Data, int Size, unsigned int* Address, unsigned short* Port )
{
    sockaddr_in Peer;
    int PeerSize = sizeof( Peer );
    int Tries = 0;
    int Received = recvfrom( Handle, *Data, Size, MSG_PEEK, (sockaddr*)&Peer, &PeerSize );

    if ( Received == SOCKET_ERROR ) {
        Error = WSAGetLastError();
        while ( Error == WSAEMSGSIZE && Tries < 25 ) {
            Tries++;
            Size *= 2;
            if ( *Data ) {
                UbiRelease( *Data );
            }
            *Data = (char*)UbiAllocate( Size );
            Received = recvfrom( Handle, *Data, Size, MSG_PEEK, (sockaddr*)&Peer, &PeerSize );
            if ( Received != SOCKET_ERROR ) {
                Received = recvfrom( Handle, *Data, Size, 0, (sockaddr*)&Peer, &PeerSize );
                *Address = Peer.sin_addr.s_addr;
                *Port = ntohs( Peer.sin_port );
                Error = 0;
                return Received;
            }
            Error = WSAGetLastError();
        }
        if ( Error == WSAEWOULDBLOCK ) {
            Error = 0;
            return 0;
        }
        return -1;
    }
    Received = recvfrom( Handle, *Data, Size, 0, (sockaddr*)&Peer, &PeerSize );
    *Address = Peer.sin_addr.s_addr;
    *Port = ntohs( Peer.sin_port );
    Error = 0;
    return Received;
}

// UbiSocket::ReceiveFrom
int UbiSocket::ReceiveFrom( char* Data, int Size, unsigned int* Address, unsigned short* Port,
    bool bPeek )
{
    sockaddr_in Peer;
    int PeerSize = sizeof( Peer );
    int Received = recvfrom( Handle, Data, Size, bPeek ? MSG_PEEK : 0, (sockaddr*)&Peer,
        &PeerSize );

    if ( Received == SOCKET_ERROR ) {
        if ( Error == WSAEWOULDBLOCK ) {
            Error = 0;
            return 0;
        }
        return -1;
    }
    *Address = Peer.sin_addr.s_addr;
    *Port = ntohs( Peer.sin_port );
    Error = 0;
    return Received;
}

// UbiSocket::ReceiveFrom
int UbiSocket::ReceiveFrom( char* Data, int Size, char* AddressText, unsigned short* Port,
    bool bPeek )
{
    sockaddr_in Peer;
    int PeerSize = sizeof( Peer );
    int Received = recvfrom( Handle, Data, Size, bPeek ? MSG_PEEK : 0, (sockaddr*)&Peer,
        &PeerSize );

    if ( Received == SOCKET_ERROR ) {
        if ( WSAGetLastError() == WSAEWOULDBLOCK ) {
            Error = 0;
            return 0;
        }
        return -1;
    }
    strncpy( AddressText, inet_ntoa( Peer.sin_addr ), 0x81 );
    *Port = ntohs( Peer.sin_port );
    Error = 0;
    return Received;
}

// UbiSocket::GetPeerAddress
bool UbiSocket::GetPeerAddress( char* AddressText, unsigned short* Port )
{
    sockaddr_in Peer;
    int PeerSize = sizeof( Peer );

    if ( getpeername( Handle, (sockaddr*)&Peer, &PeerSize ) == 0 ) {
        strncpy( AddressText, inet_ntoa( Peer.sin_addr ), 0x81 );
        *Port = ntohs( Peer.sin_port );
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::GetPeerAddress
bool UbiSocket::GetPeerAddress( unsigned int* Address, unsigned short* Port )
{
    sockaddr_in Peer;
    int PeerSize = sizeof( Peer );

    if ( getpeername( Handle, (sockaddr*)&Peer, &PeerSize ) == 0 ) {
        *Address = Peer.sin_addr.s_addr;
        *Port = ntohs( Peer.sin_port );
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::GetLocalAddress
bool UbiSocket::GetLocalAddress( char* AddressText, unsigned short* Port )
{
    sockaddr_in Peer;
    int PeerSize = sizeof( Peer );

    if ( getsockname( Handle, (sockaddr*)&Peer, &PeerSize ) == 0 ) {
        strncpy( AddressText, inet_ntoa( Peer.sin_addr ), 0x81 );
        *Port = ntohs( Peer.sin_port );
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::GetLocalAddress
bool UbiSocket::GetLocalAddress( unsigned int* Address, unsigned short* Port )
{
    sockaddr_in Local;
    int LocalSize = sizeof( Local );

    if ( getsockname( Handle, (sockaddr*)&Local, &LocalSize ) == 0 ) {
        *Address = Local.sin_addr.s_addr;
        *Port = ntohs( Local.sin_port );
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::Close
bool UbiSocket::Close()
{
    if ( closesocket( Handle ) == 0 ) {
        Handle = INVALID_SOCKET;
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::SetNonBlocking
bool UbiSocket::SetNonBlocking( bool bEnable )
{
    unsigned long Value = bEnable;

    if ( ioctlsocket( Handle, FIONBIO, &Value ) == 0 ) {
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::SetNoDelay
bool UbiSocket::SetNoDelay( bool bEnable )
{
    int Value = bEnable;

    if ( setsockopt( Handle, IPPROTO_TCP, TCP_NODELAY, (char*)&Value, sizeof( Value ) ) == 0 ) {
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::SetReuseAddress
bool UbiSocket::SetReuseAddress( bool bEnable )
{
    int Value = bEnable;

    if ( setsockopt( Handle, SOL_SOCKET, SO_REUSEADDR, (char*)&Value, sizeof( Value ) ) == 0 ) {
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::SetBroadcast
bool UbiSocket::SetBroadcast( bool bEnable )
{
    int Value = bEnable;

    if ( setsockopt( Handle, SOL_SOCKET, SO_BROADCAST, (char*)&Value, sizeof( Value ) ) == 0 ) {
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::SetSendBufferSize
bool UbiSocket::SetSendBufferSize( int Size )
{
    if ( setsockopt( Handle, SOL_SOCKET, SO_SNDBUF, (char*)&Size, sizeof( Size ) ) == 0 ) {
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::GetSendBufferSize
int UbiSocket::GetSendBufferSize()
{
    int Value;
    int Size = sizeof( Value );

    if ( getsockopt( Handle, SOL_SOCKET, SO_SNDBUF, (char*)&Value, &Size ) == 0 ) {
        Error = 0;
        return Value;
    }
    Error = WSAGetLastError();
    return -1;
}

// UbiSocket::SetReceiveBufferSize
bool UbiSocket::SetReceiveBufferSize( int Size )
{
    if ( setsockopt( Handle, SOL_SOCKET, SO_RCVBUF, (char*)&Size, sizeof( Size ) ) == 0 ) {
        Error = 0;
        return true;
    }
    Error = WSAGetLastError();
    return false;
}

// UbiSocket::GetReceiveBufferSize
int UbiSocket::GetReceiveBufferSize()
{
    int Value;
    int Size = sizeof( Value );

    if ( getsockopt( Handle, SOL_SOCKET, SO_RCVBUF, (char*)&Value, &Size ) == 0 ) {
        Error = 0;
        return Value;
    }
    Error = WSAGetLastError();
    return -1;
}
