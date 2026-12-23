// versus_ubi_tcp_protocol.h -- a connection of the ubi.com library that sends and receives bytes
//
// The name clTCPProtocol comes from the type information of the image. The names of
// all the members are invented.

#ifndef VERSUS_UBI_TCP_PROTOCOL_H
#define VERSUS_UBI_TCP_PROTOCOL_H

#include <time.h>

#include "versus_ubi_fifo.h"
#include "versus_ubi_socket.h"

// clTCPProtocol: what arrived on a stream and what waits to be sent on it.
class clTCPProtocol : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum { BlockSize = 1000, ErrorTimeout = 0x97 };

    clTCPProtocol();
    virtual ~clTCPProtocol();

    bool Receive();
    bool SendQueued();
    bool Send( const char* Data, int Size );
    bool Close();
    bool Connect( unsigned int Address, unsigned short Port );
    bool SetTimeout( int InTimeout );
    bool GetAddress( unsigned int* Address, unsigned short* Port );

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

#endif
