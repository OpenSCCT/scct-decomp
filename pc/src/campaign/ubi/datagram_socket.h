// datagram_socket.h -- a socket for datagrams, as the ubi.com library opens one
//
// The class has no virtual function and so no type information: its name and the names of its
// members are invented.

#ifndef CAMPAIGN_UBI_DATAGRAM_SOCKET_H
#define CAMPAIGN_UBI_DATAGRAM_SOCKET_H

#include "socket.h"

class UbiDatagramSocket : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum { ErrorConnectionReset = 10054, MaxDatagramSize = 0x400 };

    UbiDatagramSocket( int InSendBufferSize, int InReceiveBufferSize );
    ~UbiDatagramSocket();

    bool Open( unsigned int Address, unsigned short Port, bool bBroadcast, bool bReuseAddress );
    bool Close();
    bool SendTo( const char* Data, int Size, const char* Host, unsigned short Port );
    bool SendTo( const unsigned char* Data, int Size, unsigned int Address,
        unsigned short Port );
    char* Receive( char* Host, unsigned short* Port, int* Size );
    unsigned char* Receive( unsigned int* Address, unsigned short* Port, int* Size );
    bool Receive( char* Data, int Capacity, int* Size, unsigned int* Address,
        unsigned short* Port );

    int SendBufferSize;                         // the system's own size when zero
    int ReceiveBufferSize;
    UbiSocket Socket;
    int Error;
};

#endif
