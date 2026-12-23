// versus_ubi_message_buffer.cpp -- CMessageBuffer: the datagrams of the CD key requests

#include "versus_ubi_message_buffer.h"

// CMessageBuffer::CMessageBuffer: opens a socket on a port.
CMessageBuffer::CMessageBuffer( unsigned short InPort )
{
    Port = InPort;
    Socket = new UbiDatagramSocket( 0, 0 );
    bOpen = Socket->Open( 0, Port, false, false );
}

// CMessageBuffer::~CMessageBuffer: closes the socket and drops every datagram.
CMessageBuffer::~CMessageBuffer()
{
    delete Socket;
    Socket = 0;
    Clear();
}

// CMessageBuffer::SendAll: sends the datagrams that wait.
bool CMessageBuffer::SendAll()
{
    if ( !bOpen ) {
        bOpen = Socket->Open( 0, Port, false, true );
        if ( !bOpen ) {
            return false;
        }
    }
    for ( ExtAlloc::list<UbiDatagram*>::iterator Current = Outgoing.begin(); Current != Outgoing.end();
          ++Current ) {
        Socket->SendTo( ( *Current )->Data, ( *Current )->Size, ( *Current )->Host,
            ( *Current )->Port );
        UbiRelease( ( *Current )->Data );
        UbiRelease( *Current );
    }
    Outgoing.clear();
    return true;
}

// CMessageBuffer::Receive: takes a datagram that came in and reads its message.
bool CMessageBuffer::Receive( char* Host, unsigned short* InPort, clDataList* Message )
{
    if ( !bOpen ) {
        bOpen = Socket->Open( 0, Port, false, true );
        if ( !bOpen ) {
            return false;
        }
    }

    int Size = 0;
    char* Bytes = Socket->Receive( Host, InPort, &Size );

    if ( Bytes != 0 ) {
        UbiDatagram Datagram;

        Datagram.Data = (char*)UbiAllocate( Size );
        Datagram.Size = Size;
        memcpy( Datagram.Data, Bytes, Size );
        UbiRelease( Bytes );
        strncpy( Datagram.Host, Host, sizeof( Datagram.Host ) - 1 );
        Datagram.Port = *InPort;

        clCDKeyMessage Reader( Datagram.Data, Datagram.Size );
        bool bRead = Reader.Read( Message );

        if ( Datagram.Data ) {
            UbiRelease( Datagram.Data );
        }
        return bRead;
    }
    if ( Socket->Error == UbiDatagramSocket::ErrorConnectionReset ) {
        delete Socket;
        Socket = new UbiDatagramSocket( 0, 0 );
        bOpen = Socket->Open( 0, Port, false, false );
    }
    return false;
}

// CMessageBuffer::Post: puts a message in line to be sent.
bool CMessageBuffer::Post( const char* Host, unsigned short ToPort, const clDataList& Message )
{
    UbiDatagram Datagram;

    Datagram.Port = ToPort;
    strncpy( Datagram.Host, Host, sizeof( Datagram.Host ) - 1 );
    Datagram.unk_81 = false;

    clCDKeyMessage Writer( &Message );

    Writer.Write( 0, &Datagram.Size );
    Datagram.Data = (char*)UbiAllocate( Datagram.Size );
    if ( !Writer.Write( Datagram.Data, &Datagram.Size ) ) {
        if ( Datagram.Data ) {
            UbiRelease( Datagram.Data );
        }
        return false;
    }

    UbiDatagram* Waiting = (UbiDatagram*)UbiAllocate( sizeof( UbiDatagram ) );

    *Waiting = Datagram;
    Outgoing.push_back( Waiting );
    return true;
}

// CMessageBuffer::Clear: drops every datagram.
void CMessageBuffer::Clear()
{
    ClearIncoming();
    ClearOutgoing();
}

// CMessageBuffer::ClearIncoming: drops the datagrams that came in.
void CMessageBuffer::ClearIncoming()
{
    for ( ExtAlloc::list<UbiDatagram*>::iterator Current = Incoming.begin(); Current != Incoming.end();
          ++Current ) {
        UbiRelease( ( *Current )->Data );
        UbiRelease( *Current );
    }
    Incoming.clear();
}

// CMessageBuffer::ClearOutgoing: drops the datagrams that wait to be sent.
void CMessageBuffer::ClearOutgoing()
{
    for ( ExtAlloc::list<UbiDatagram*>::iterator Current = Outgoing.begin(); Current != Outgoing.end();
          ++Current ) {
        UbiRelease( ( *Current )->Data );
        UbiRelease( *Current );
    }
    Outgoing.clear();
}
