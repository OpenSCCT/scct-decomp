// versus_ubi_socket.h -- the socket wrapper of the ubi.com online library
//
// The class has no virtual function and so no type information: its name and the names of its
// members are descriptive and invented.

#ifndef VERSUS_UBI_SOCKET_H
#define VERSUS_UBI_SOCKET_H

#include "versus_ubi_allocation.h"

typedef unsigned int SOCKET;

struct in_addr {
    unsigned long s_addr;
};

struct sockaddr {
    unsigned short sa_family;
    char sa_data[14];
};

struct sockaddr_in {
    short sin_family;
    unsigned short sin_port;
    in_addr sin_addr;
    char sin_zero[8];
};

struct fd_set {
    unsigned int fd_count;
    SOCKET fd_array[64];
};

struct timeval {
    long tv_sec;
    long tv_usec;
};

enum { INVALID_SOCKET = -1, SOCKET_ERROR = -1 };
enum { AF_INET = 2, SOCK_STREAM = 1, SOCK_DGRAM = 2, IPPROTO_TCP = 6, TCP_NODELAY = 1 };
enum { SOL_SOCKET = 0xffff, SO_REUSEADDR = 4, SO_BROADCAST = 0x20, SO_SNDBUF = 0x1001 };
enum { SO_RCVBUF = 0x1002, SO_ERROR = 0x1007, MSG_PEEK = 2, FIONBIO = 0x8004667e };
enum { WSAEWOULDBLOCK = 10035, WSAEMSGSIZE = 10040 };

extern "C" {
__declspec(dllimport) SOCKET __stdcall socket( int Family, int Type, int Protocol );
__declspec(dllimport) int __stdcall closesocket( SOCKET Socket );
__declspec(dllimport) int __stdcall bind( SOCKET Socket, const sockaddr* Address, int Size );
__declspec(dllimport) int __stdcall connect( SOCKET Socket, const sockaddr* Address, int Size );
__declspec(dllimport) int __stdcall select( int Count, fd_set* Read, fd_set* Write,
    fd_set* Except, const timeval* Timeout );
__declspec(dllimport) int __stdcall ioctlsocket( SOCKET Socket, long Command,
    unsigned long* Argument );
__declspec(dllimport) int __stdcall setsockopt( SOCKET Socket, int Level, int Name,
    const char* Value, int Size );
__declspec(dllimport) int __stdcall getsockopt( SOCKET Socket, int Level, int Name, char* Value,
    int* Size );
__declspec(dllimport) int __stdcall getsockname( SOCKET Socket, sockaddr* Address, int* Size );
__declspec(dllimport) int __stdcall send( SOCKET Socket, const char* Data, int Size, int Flags );
__declspec(dllimport) int __stdcall sendto( SOCKET Socket, const char* Data, int Size, int Flags,
    const sockaddr* Address, int AddressSize );
__declspec(dllimport) int __stdcall recv( SOCKET Socket, char* Data, int Size, int Flags );
__declspec(dllimport) int __stdcall recvfrom( SOCKET Socket, char* Data, int Size, int Flags,
    sockaddr* Address, int* AddressSize );
__declspec(dllimport) unsigned short __stdcall ntohs( unsigned short Value );
__declspec(dllimport) unsigned long __stdcall ntohl( unsigned long Value );
__declspec(dllimport) char* __stdcall inet_ntoa( in_addr Address );
__declspec(dllimport) int __stdcall WSAGetLastError();
int __stdcall __WSAFDIsSet( SOCKET Socket, fd_set* Set );
}

class UbiSocket : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Kind { None = 0, Stream = 1, Datagram = 2 };

    UbiSocket();
    ~UbiSocket();
    int GetError();

    bool CreateStream();
    bool CreateDatagram();
    bool Bind( unsigned int Address, unsigned short Port );
    bool Connect( unsigned int Address, unsigned short Port );
    int Send( const char* Data, int Size );
    int SendTo( const char* Data, int Size, const char* Name, unsigned short Port );
    int SendTo( const char* Data, int Size, unsigned int Address, unsigned short Port );
    int Receive( char* Data, int Size );
    int ReceiveFrom( char** Data, int Size, char* AddressText, unsigned short* Port );
    int ReceiveFrom( char** Data, int Size, unsigned int* Address, unsigned short* Port );
    int ReceiveFrom( char* Data, int Size, unsigned int* Address, unsigned short* Port,
        bool bPeek );
    bool GetLocalAddress( unsigned int* Address, unsigned short* Port );
    bool Close();
    bool SetNonBlocking( bool bEnable );
    bool SetNoDelay( bool bEnable );
    bool SetReuseAddress( bool bEnable );
    bool SetBroadcast( bool bEnable );
    bool SetSendBufferSize( int Size );
    bool SetReceiveBufferSize( int Size );

    SOCKET Handle;
    int Error;
    char SocketKind;
};

#endif
