// versus_ubi_tcp_protocol.h -- a connection of the ubi.com library that sends and receives bytes
//
// The name clTCPProtocol comes from the type information of the image. UbiSocket has none: its
// name and the names of all the members are invented.

#ifndef VERSUS_UBI_TCP_PROTOCOL_H
#define VERSUS_UBI_TCP_PROTOCOL_H

#include "versus_ubi_pointer_list.h"

typedef unsigned int SOCKET;

class clMemoryElement;

// clFifo: the library's queue of bytes. versus_ubi_fifo.cpp has its members; its destructor is
// a function of its own, which is what the connection calls.
class clFifo : public clPointerList<clMemoryElement*> {
public:
    clFifo();
    virtual ~clFifo();

    bool Write( const char* Source, int Size );
    bool Read( int Size, char* Target );
    bool Peek( int Size, char* Target ) const;
    bool Clear();

    int Used;
    int Limit;
};

// UbiSocket: the library's wrapper of a socket. versus_ubi_socket.cpp has its members.
class UbiSocket : public virtual ExtAlloc::OverrideAllocOperators {
public:
    UbiSocket();
    ~UbiSocket();
    int GetError();

    bool CreateStream();
    bool Bind( unsigned int Address, unsigned short Port );
    bool Connect( unsigned int Address, unsigned short Port );
    int Send( const char* Data, int Size );
    int Receive( char* Data, int Size );
    bool Close();
    bool SetNonBlocking( bool bEnable );
    bool SetNoDelay( bool bEnable );

    SOCKET Handle;
    int Error;
    char SocketKind;
};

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
