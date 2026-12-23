// ubi_client_addresses.h -- the libraries through which the ubi.com client learns addresses
//
// The Windows sockets declarations are the public ones; the other names are ours.
#ifndef VERSUS_SERVICE_UBI_CLIENT_ADDRESSES_H
#define VERSUS_SERVICE_UBI_CLIENT_ADDRESSES_H

#include "ubi_client.h"
#include "../ubi/ubi_globals.h"
#include "../core/windows_sockets.h"

typedef unsigned int SOCKET;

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
__declspec(dllimport) int __stdcall WSAIoctl(SOCKET Socket, DWORD Code, void *In, DWORD InSize,
    void *Out,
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
    INT LobbyId;
    INT RoomId;
};

// The address service's library.
typedef void (__stdcall *FAddressAnswer)(BYTE Handle, INT Result, const INT *Slot,
    const FUbiMappedAddress *Address);
typedef void (__stdcall *FAddressSend)(INT A, const INT *Slot, const void *Data, INT Size,
    const FUbiMappedAddress *Address);
INT __stdcall UbiAddressStart(FUbiServer *Server, INT Port, const ANSICHAR *User,
    const ANSICHAR *Game,
    const ANSICHAR *Version, INT Timeout);
void UbiAddressStop();
INT UbiAddressTick();
INT __stdcall UbiAddressRequest(BYTE *Handle, FAddressSend Send, const INT *SendSlot,
    FAddressAnswer Answer, const INT *AnswerSlot);
BYTE __stdcall GetLocalAddress(ANSICHAR *Address, ANSICHAR *Netmask, INT Kind, INT Index);

void __stdcall SendAddressPacket(INT A, const INT *Slot, const void *Data, INT Size,
    const FUbiMappedAddress *Address);
void __stdcall AddressAnswer(BYTE Handle, INT Result, const INT *Slot,
    const FUbiMappedAddress *Address);

INT SendGamePacket(const void *Data, INT Size, in_addr Address, _WORD Port, INT Socket);

#endif
