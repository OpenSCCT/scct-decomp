// tcp_protocol.h -- a connection of the ubi.com library that sends and receives bytes
//
// The name clTCPProtocol comes from the type information of the image. The names of
// all the members are invented.

#ifndef CAMPAIGN_UBI_TCP_PROTOCOL_H
#define CAMPAIGN_UBI_TCP_PROTOCOL_H

#include <time.h>

#include "fifo.h"
#include "socket.h"

// clTCPProtocol: what arrived on a stream and what waits to be sent on it.
class clTCPProtocol : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum { BlockSize = 1000, ErrorTimeout = 0x97 };

    clTCPProtocol();
    virtual ~clTCPProtocol();

    bool Receive();
    bool SendQueued();
    bool Send( const char* Data, int Size );
    int SendNow( const char* Data, int Size );
    int ReceiveNow( char* Data, int Size );
    bool Close();
    bool Connect( unsigned int Address, unsigned short Port );
    bool Connect( const char* Host, unsigned short Port );
    void PrintState();
    bool SetTimeout( int InTimeout );
    bool GetLocalAddress( char* Address, unsigned short* Port );
    bool GetLocalAddress( unsigned int* Address, unsigned short* Port );
    bool GetPeerAddress( char* Address, unsigned short* Port );
    bool GetPeerAddress( unsigned int* Address, unsigned short* Port );

    // GetIdleTime: the seconds since something was sent.
    unsigned int GetIdleTime() const
    {
        return time( 0 ) - LastSendTime;
    }

    clFifo Received;
    clFifo ToSend;
    UbiSocket Socket;
    int Error;
    bool bConnected;
    long LastSendTime;
    long LastReceiveTime;
    unsigned int Timeout;                       // seconds without a byte; none when zero
};

// clTCPClient: a stream this program opens itself, or one a server took. The name comes from the
// type information of the image.
class clTCPClient : public clTCPProtocol {
public:
    clTCPClient()
    {
    }

    clTCPClient( const UbiSocket* InSocket );
};

// clTCPServer: waits for connections. The name comes from the type information of the image.
class clTCPServer : public clTCPProtocol {
public:
    bool Open( unsigned short Port );
    clTCPClient* Accept();
};

#endif
