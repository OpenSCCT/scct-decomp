// host_address.h -- addresses of hosts, and of this one, in the ubi.com library
//
// The Windows sockets declarations are the public ones; the other names are invented.

#ifndef CAMPAIGN_UBI_HOST_ADDRESS_H
#define CAMPAIGN_UBI_HOST_ADDRESS_H

#include "socket.h"
#include "../core/windows_sockets.h"
#include "network_order.h"

// The address of one interface, with room for the longer addresses of version 6.
union sockaddr_gen {
    sockaddr_in AddressIn;
    char Room[24];
};

struct INTERFACE_INFO {
    unsigned long iiFlags;
    sockaddr_gen iiAddress;
    sockaddr_gen iiBroadcastAddress;
    sockaddr_gen iiNetmask;
};

enum { SIO_GET_INTERFACE_LIST = 0x4004747f };

extern "C" {
__declspec(dllimport) int __stdcall WSAStartup( unsigned short Version, WSADATA* Data );
__declspec(dllimport) int __stdcall WSACleanup();
__declspec(dllimport) int __stdcall WSAIoctl( SOCKET Socket, unsigned long Code, void* In,
    unsigned long InSize, void* Out, unsigned long OutSize, unsigned long* Bytes,
    void* Overlapped, void* Completion );
__declspec(dllimport) hostent* __stdcall gethostbyname( const char* Name );
__declspec(dllimport) unsigned long __stdcall inet_addr( const char* Text );
}

unsigned long __stdcall ParseAddress( const char* Text );

// AddressRange: the addresses that share their first bits with one.
class AddressRange {
public:
    AddressRange( const char* Text, int InBits )
    {
        Address = ParseAddress( Text );
        Bits = InBits;
    }

    unsigned long Address;
    int Bits;
};

// Which addresses GetLocalAddress takes.
enum LocalAddressKind {
    ReservedAddress = 0,
    PublicAddress = 1
};

bool __stdcall SetConnectTimeout( int Seconds );
bool __stdcall StartSockets( const char* HostName );
bool __stdcall StopSockets();
bool __stdcall SleepMicroseconds( int Microseconds );
bool __stdcall IsLocalAddress( const char* Address );
bool __stdcall WriteAddress( in_addr Address, char* Text );
bool __stdcall IsInRange( in_addr Address, AddressRange Range );
bool __stdcall GetLocalAddress( char* Address, char* Netmask, int Kind, int Index );
void __stdcall GetAddressFamily( char Version, char* Family );
bool __stdcall NewSocketAddress( char Version, const char* HostName, unsigned short Port,
    sockaddr_in** Address, int* Size );
bool __stdcall MakeSocketAddress( unsigned int HostAddress, unsigned short Port,
    sockaddr_in* Address );
bool __stdcall ResolveAddress( const char* HostName, unsigned int* Address );

#endif
