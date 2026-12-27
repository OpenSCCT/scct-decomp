// datagram_socket.cpp -- a socket for datagrams, as the ubi.com library opens one

#include "datagram_socket.h"

#include <string.h>

// Writes a line for the programmer; empty in the retail program. The name is invented.
void __cdecl UbiTrace( const char* Format, ... );

// UbiDatagramSocket::UbiDatagramSocket
UbiDatagramSocket::UbiDatagramSocket( int InSendBufferSize, int InReceiveBufferSize )
{
    SendBufferSize = InSendBufferSize;
    ReceiveBufferSize = InReceiveBufferSize;
}

// UbiDatagramSocket::~UbiDatagramSocket
UbiDatagramSocket::~UbiDatagramSocket()
{
    Socket.Close();
}

// UbiDatagramSocket::Open
bool UbiDatagramSocket::Open( unsigned int Address, unsigned short Port, bool bBroadcast,
    bool bReuseAddress )
{
    Socket.CreateDatagram();
    Socket.SetNonBlocking( true );
    if ( bReuseAddress ) {
        Socket.SetReuseAddress( true );
    }
    if ( bBroadcast ) {
        Socket.SetBroadcast( true );
    }
    if ( SendBufferSize > 0 ) {
        Socket.SetSendBufferSize( SendBufferSize );
    }
    if ( ReceiveBufferSize > 0 ) {
        Socket.SetReceiveBufferSize( ReceiveBufferSize );
    }
    if ( !Socket.Bind( Address, Port ) ) {
        UbiTrace( "Udp bind error\n" );
        Error = Socket.GetError();
        return false;
    }
    return true;
}

// UbiDatagramSocket::Close
bool UbiDatagramSocket::Close()
{
    Socket.Close();
    return true;
}

// UbiDatagramSocket::SendTo: whether the whole datagram went out.
bool UbiDatagramSocket::SendTo( const char* Data, int Size, const char* Host,
    unsigned short Port )
{
    if ( Socket.SendTo( Data, Size, Host, Port ) == Size ) {
        return true;
    }
    return false;
}

// UbiDatagramSocket::SendTo
bool UbiDatagramSocket::SendTo( const unsigned char* Data, int Size, unsigned int Address,
    unsigned short Port )
{
    if ( Socket.SendTo( (const char*)Data, Size, Address, Port ) == Size ) {
        return true;
    }
    return false;
}

// UbiDatagramSocket::Receive: a datagram that came, in storage the caller releases, or null.
char* UbiDatagramSocket::Receive( char* Host, unsigned short* Port, int* Size )
{
    char* Buffer = 0;

    Buffer = (char*)UbiAllocate( MaxDatagramSize );
    *Size = Socket.ReceiveFrom( &Buffer, MaxDatagramSize, Host, Port );
    Error = Socket.GetError();
    if ( *Size > 0 ) {
        char* Data = (char*)UbiAllocate( *Size );

        memcpy( Data, Buffer, *Size );
        if ( Buffer != 0 ) {
            UbiRelease( Buffer );
        }
        return Data;
    }
    if ( Buffer != 0 ) {
        UbiRelease( Buffer );
    }
    return 0;
}

// UbiDatagramSocket::Receive
unsigned char* UbiDatagramSocket::Receive( unsigned int* Address, unsigned short* Port,
    int* Size )
{
    unsigned char* Buffer = 0;

    Buffer = (unsigned char*)UbiAllocate( MaxDatagramSize );
    *Size = Socket.ReceiveFrom( (char**)&Buffer, MaxDatagramSize, Address, Port );
    Error = Socket.GetError();
    if ( *Size > 0 ) {
        unsigned char* Data = (unsigned char*)UbiAllocate( *Size );

        memcpy( Data, Buffer, *Size );
        if ( Buffer != 0 ) {
            UbiRelease( Buffer );
        }
        return Data;
    }
    if ( Buffer != 0 ) {
        UbiRelease( Buffer );
    }
    return 0;
}

// UbiDatagramSocket::Receive: takes one datagram into a buffer of the caller.
bool UbiDatagramSocket::Receive( char* Data, int Capacity, int* Size, unsigned int* Address,
    unsigned short* Port )
{
    int Received = Socket.ReceiveFrom( Data, Capacity, Address, Port, false );

    *Size = Received;
    return Received > 0 ? true : false;
}
