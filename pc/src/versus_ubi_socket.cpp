// versus_ubi_socket.cpp -- the socket wrapper of the ubi.com online library
#include "versus_ubi_socket.h"
#include <string.h>

// guess: fills in a socket address. Recorded by address.
bool __stdcall MakeSocketAddress( unsigned int HostAddress, unsigned short Port,
    sockaddr_in* Address );

extern long GConnectTimeout;                    // seconds; name invented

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
