// tcp_connection.cpp -- a connection of the ubi.com library that sends and receives bytes
#include "tcp_protocol.h"
#include <stdio.h>
#include <time.h>
#include "network_order.h"

// Writes a line for the programmer; empty in the retail program. The name is invented.
void __cdecl UbiTrace( const char* Format, ... );

// clTCPProtocol::clTCPProtocol
clTCPProtocol::clTCPProtocol()
{
    Error = 0;
    Timeout = 0;
    LastSendTime = time( 0 );
    LastReceiveTime = time( 0 );
    bConnected = false;
}

// clTCPProtocol::~clTCPProtocol
clTCPProtocol::~clTCPProtocol()
{
    Close();
}

// clTCPProtocol::SetTimeout
bool clTCPProtocol::SetTimeout( int InTimeout )
{
    Timeout = InTimeout;
    return true;
}

// clTCPProtocol::Receive: takes in every byte that has arrived.
bool clTCPProtocol::Receive()
{
    char Block[BlockSize];
    int Count;

    do {
        Count = Socket.Receive( Block, BlockSize );
        if ( Count > 0 ) {
            Received.Write( Block, Count );
            LastReceiveTime = time( 0 );
        }
    } while ( Count == BlockSize );

    long Now = time( 0 );

    if ( Timeout > 0 && (unsigned int)( Now - LastReceiveTime ) > Timeout ) {
        Error = ErrorTimeout;
        UbiTrace( "Timeout: %d : %d \n", Now, LastReceiveTime );
    }
    if ( Socket.GetError() != 0 ) {
        Error = Socket.GetError();
    }
    return Error ? false : true;
}

// clTCPProtocol::SendQueued: sends what could not go out before.
bool clTCPProtocol::SendQueued()
{
    char Block[BlockSize];

    do {
        if ( ToSend.Used == 0 ) {
            break;
        }

        int Count = ToSend.Used > BlockSize ? BlockSize : ToSend.Used;

        ToSend.Peek( Count, Block );

        int Sent = Socket.Send( Block, Count );

        if ( Sent <= 0 ) {
            break;
        }
        ToSend.Read( Sent, Block );
        LastSendTime = time( 0 );
    } while ( true );
    return Error ? false : true;
}

// clTCPProtocol::Send: sends at once what it can and queues the rest.
bool clTCPProtocol::Send( const char* Data, int Size )
{
    bool bSent = false;

    if ( ToSend.Used == 0 ) {
        int Done = 0;
        int Left = Size;
        int Count = 1;

        while ( Left > 0 && Count > 0 ) {
            Count = Socket.Send( Data + Done, Left > BlockSize ? BlockSize : Left );
            if ( Count > 0 ) {
                Left -= Count;
                Done += Count;
                bSent = true;
                LastSendTime = time( 0 );
            }
        }
        if ( bSent && Left != 0 ) {
            ToSend.Write( Data + Done, Size - Done );
        }
    } else {
        ToSend.Write( Data, Size );
        bSent = true;
    }
    return bSent;
}

// clTCPProtocol::Close
bool clTCPProtocol::Close()
{
    bConnected = false;
    ToSend.Clear();
    if ( !Socket.Close() ) {
        Error = Socket.GetError();
        return false;
    }
    return true;
}

// clTCPProtocol::GetLocalAddress: the address and port at this end, as a text.
bool clTCPProtocol::GetLocalAddress( char* Address, unsigned short* Port )
{
    Socket.GetLocalAddress( Address, Port );
    return true;
}

// clTCPProtocol::GetLocalAddress
bool clTCPProtocol::GetLocalAddress( unsigned int* Address, unsigned short* Port )
{
    Socket.GetLocalAddress( Address, Port );
    return true;
}

// clTCPProtocol::GetPeerAddress: the address and port at the other end, as a text.
bool clTCPProtocol::GetPeerAddress( char* Address, unsigned short* Port )
{
    Socket.GetPeerAddress( Address, Port );
    return true;
}

// clTCPProtocol::GetPeerAddress
bool clTCPProtocol::GetPeerAddress( unsigned int* Address, unsigned short* Port )
{
    Socket.GetPeerAddress( Address, Port );
    return true;
}

// clTCPProtocol::Connect
bool clTCPProtocol::Connect( unsigned int Address, unsigned short Port )
{
    bool bOpen = Socket.CreateStream() && Socket.Bind( INADDR_ANY, 0 ) && Socket.SetNonBlocking( true )
        && Socket.Connect( Address, Port ) && Socket.SetNoDelay( true );

    if ( !bOpen ) {
        char AddressText[128];

        Error = Socket.GetError();
        Socket.Close();

        unsigned long HostAddress = ntohl( Address );
        const unsigned char* Bytes = (const unsigned char*)&HostAddress;

        _snprintf( AddressText, 16, "%d.%d.%d.%d", Bytes[3], Bytes[2], Bytes[1], Bytes[0] );
        return false;
    }
    Error = 0;
    LastSendTime = time( 0 );
    LastReceiveTime = time( 0 );
    bConnected = true;
    return true;
}

// clTCPProtocol::SendNow: sends without waiting for what is queued.
int clTCPProtocol::SendNow( const char* Data, int Size )
{
    int Count = Socket.Send( Data, Size );

    if ( Socket.GetError() != 0 ) {
        Error = Socket.GetError();
    }
    return Count;
}

// clTCPProtocol::ReceiveNow: takes in bytes without queuing them.
int clTCPProtocol::ReceiveNow( char* Data, int Size )
{
    int Count = Socket.Receive( Data, Size );

    if ( Socket.GetError() != 0 ) {
        Error = Socket.GetError();
    }
    return Count;
}

// clTCPProtocol::PrintState
void clTCPProtocol::PrintState()
{
    printf( "Connection=%d\n", bConnected );
}

// clTCPProtocol::Connect
bool clTCPProtocol::Connect( const char* Host, unsigned short Port )
{
    bool bOpen = Socket.CreateStream() && Socket.Bind( INADDR_ANY, 0 ) && Socket.SetNonBlocking( true )
        && Socket.Connect( Host, Port ) && Socket.SetNoDelay( true );

    if ( !bOpen ) {
        Error = Socket.GetError();
        Close();
        return false;
    }
    Error = 0;
    LastSendTime = time( 0 );
    LastReceiveTime = time( 0 );
    bConnected = true;
    return true;
}
