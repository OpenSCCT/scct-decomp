// versus_ubi_client_addresses.h -- the libraries through which the ubi.com client learns addresses
//
// The Windows sockets declarations are the public ones; the other names are ours.
#ifndef VERSUS_UBI_CLIENT_ADDRESSES_H
#define VERSUS_UBI_CLIENT_ADDRESSES_H

#include "versus_ubi_client.h"

typedef unsigned int SOCKET;

struct in_addr {
    DWORD s_addr;
};

struct sockaddr_in {
    short sin_family;
    _WORD sin_port;
    in_addr sin_addr;
    char sin_zero[8];
};

// One entry of the interface list a socket gives.
struct FInterfaceInfo {
    DWORD Flags;
    sockaddr_in Address;
    BYTE unk_14[8];
    sockaddr_in Broadcast;
    BYTE unk_2c[8];
    sockaddr_in Netmask;
    BYTE unk_44[8];
};

#define AF_INET 2
#define SOCK_DGRAM 2
#define IPPROTO_UDP 17
#define SIO_GET_INTERFACE_LIST 0x4004747f

extern "C" {
SOCKET __stdcall socket(int Family, int Type, int Protocol);
int __stdcall closesocket(SOCKET Socket);
_WORD __stdcall htons(_WORD Value);
_WORD __stdcall ntohs(_WORD Value);
DWORD __stdcall inet_addr(const char *Text);
__declspec(dllimport) DWORD __stdcall htonl(DWORD Value);
__declspec(dllimport) char *__stdcall inet_ntoa(in_addr Address);
__declspec(dllimport) int __stdcall WSAIoctl(SOCKET Socket, DWORD Code, void *In, DWORD InSize, void *Out,
    DWORD OutSize, DWORD *Bytes, void *Overlapped, void *Completion);
}

// A connection of the network driver, as far as this file needs it.
class UNetConnection {
public:
    BYTE unk_0[0x49e0];
    sockaddr_in RemoteAddress;
};

// What the host sends a player to open the way through both routers. A player sends the tag alone.
struct FUbiHolePacket {
    ANSICHAR Tag[4];
    INT RoomId;
    INT GroupId;
};

// The address service's library.
typedef void (__stdcall *FAddressAnswer)(BYTE Handle, INT Result, const INT *Slot,
    const FUbiMappedAddress *Address);
typedef void (__stdcall *FAddressSend)(INT A, const INT *Slot, const void *Data, INT Size,
    const FUbiMappedAddress *Address);
INT __stdcall UnkFunc_10b6a6a0(FUbiServer *Server, INT Port, const ANSICHAR *User, const ANSICHAR *Game,
    const ANSICHAR *Version, INT Timeout);
void UnkFunc_10b6a7c0();
INT UnkFunc_10b6a7f0();
INT __stdcall UnkFunc_10b6a810(BYTE *Handle, FAddressSend Send, const INT *SendSlot,
    FAddressAnswer Answer, const INT *AnswerSlot);
BYTE __stdcall UnkFunc_10b6eae0(ANSICHAR *Address, ANSICHAR *Netmask, INT C, INT D);

void __stdcall SendAddressPacket(INT A, const INT *Slot, const void *Data, INT Size,
    const FUbiMappedAddress *Address);
void __stdcall AddressAnswer(BYTE Handle, INT Result, const INT *Slot, const FUbiMappedAddress *Address);

INT SendGamePacket(const void *Data, INT Size, in_addr Address, _WORD Port, INT Socket);

extern FUbiClient *GUbiClient;
extern _WORD GListenPort;

#endif
