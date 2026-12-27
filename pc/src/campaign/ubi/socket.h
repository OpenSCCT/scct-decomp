// socket.h -- the socket wrapper of the ubi.com online library
//
// The class has no virtual function and so no type information: its name and the names of its
// members are descriptive and invented.

#ifndef CAMPAIGN_UBI_SOCKET_H
#define CAMPAIGN_UBI_SOCKET_H

#include "allocation.h"
#include "../core/windows_sockets.h"
#include "network_order.h"

typedef unsigned int SOCKET;

enum { INVALID_SOCKET = -1, SOCKET_ERROR = -1 };
const unsigned int INADDR_ANY = 0;
enum { AF_UNIX = 1, AF_INET = 2, SOCK_STREAM = 1, SOCK_DGRAM = 2, IPPROTO_TCP = 6, TCP_NODELAY = 1 };
enum { SOMAXCONN = 0x7fffffff };
enum { SOL_SOCKET = 0xffff, SO_REUSEADDR = 4, SO_BROADCAST = 0x20, SO_SNDBUF = 0x1001 };
enum { SO_RCVBUF = 0x1002, SO_ERROR = 0x1007, MSG_PEEK = 2, FIONBIO = 0x8004667e };
enum { WSAEWOULDBLOCK = 10035, WSAEMSGSIZE = 10040 };

extern "C" {
__declspec(dllimport) SOCKET __stdcall socket( int Family, int Type, int Protocol );
__declspec(dllimport) int __stdcall closesocket( SOCKET Socket );
__declspec(dllimport) int __stdcall bind( SOCKET Socket, const sockaddr* Address, int Size );
__declspec(dllimport) int __stdcall connect( SOCKET Socket, const sockaddr* Address, int Size );
__declspec(dllimport) int __stdcall listen( SOCKET Socket, int Count );
__declspec(dllimport) SOCKET __stdcall accept( SOCKET Socket, sockaddr* Address, int* Size );
__declspec(dllimport) int __stdcall getpeername( SOCKET Socket, sockaddr* Address, int* Size );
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
__declspec(dllimport) char* __stdcall inet_ntoa( in_addr Address );
__declspec(dllimport) int __stdcall WSAGetLastError();
int __stdcall __WSAFDIsSet( SOCKET Socket, fd_set* Set );
}

class UbiSocket : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum Kind { None = 0, Stream = 1, Datagram = 2, Local = 3 };

    UbiSocket();
    UbiSocket( SOCKET InHandle, char InKind );
    ~UbiSocket();
    int GetError();

    bool CreateStream();
    bool CreateDatagram();
    bool CreateLocal();
    bool Bind( const char* Name, unsigned short Port );
    bool Bind( unsigned int Address, unsigned short Port );
    bool Listen();
    bool Accept( UbiSocket** Accepted );
    bool Connect( unsigned int Address, unsigned short Port );
    bool Connect( const char* Host, unsigned short Port );
    int Send( const char* Data, int Size );
    int SendTo( const char* Data, int Size, const char* Name, unsigned short Port );
    int SendTo( const char* Data, int Size, unsigned int Address, unsigned short Port );
    int Receive( char* Data, int Size );
    int ReceiveFrom( char** Data, int Size, char* AddressText, unsigned short* Port );
    int ReceiveFrom( char** Data, int Size, unsigned int* Address, unsigned short* Port );
    int ReceiveFrom( char* Data, int Size, unsigned int* Address, unsigned short* Port,
        bool bPeek );
    int ReceiveFrom( char* Data, int Size, char* AddressText, unsigned short* Port, bool bPeek );
    bool GetLocalAddress( unsigned int* Address, unsigned short* Port );
    bool GetPeerAddress( char* AddressText, unsigned short* Port );
    bool GetPeerAddress( unsigned int* Address, unsigned short* Port );
    bool GetLocalAddress( char* AddressText, unsigned short* Port );
    bool Close();
    bool SetNonBlocking( bool bEnable );
    bool SetNoDelay( bool bEnable );
    bool SetReuseAddress( bool bEnable );
    bool SetBroadcast( bool bEnable );
    bool SetSendBufferSize( int Size );
    int GetSendBufferSize();
    bool SetReceiveBufferSize( int Size );
    int GetReceiveBufferSize();

    SOCKET Handle;
    int Error;
    char SocketKind;
};

#endif
