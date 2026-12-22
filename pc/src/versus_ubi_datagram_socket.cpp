// versus_ubi_datagram_socket.cpp -- a socket for datagrams, as the ubi.com library opens one
#include "versus_ubi_datagram_socket.h"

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
