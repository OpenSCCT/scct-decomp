// versus_ubi_datagram_socket.h -- a socket for datagrams, as the ubi.com library opens one
//
// The class has no virtual function and so no type information: its name and the names of its
// members are invented.

#ifndef VERSUS_UBI_DATAGRAM_SOCKET_H
#define VERSUS_UBI_DATAGRAM_SOCKET_H

#include "versus_ubi_socket.h"

class UbiDatagramSocket : public virtual ExtAlloc::OverrideAllocOperators {
public:
    UbiDatagramSocket( int InSendBufferSize, int InReceiveBufferSize );
    ~UbiDatagramSocket();

    bool Open( unsigned int Address, unsigned short Port, bool bBroadcast, bool bReuseAddress );
    bool Close();
    bool SendTo( const unsigned char* Data, int Size, unsigned int Address,
        unsigned short Port );
    unsigned char* Receive( unsigned int* Address, unsigned short* Port, int* Size );

    int SendBufferSize;                         // the system's own size when zero
    int ReceiveBufferSize;
    UbiSocket Socket;
    int Error;
};

#endif
