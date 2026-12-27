// tcp_net_driver.h -- IpDrv.TcpNetDriver and the connections it reads packets for
//
// Offsets come from the retail code at 0x180b80 and 0x180640. Class names come from the retail
// class registrations; the other names are ours.
#ifndef VERSUS_IPDRV_TCP_NET_DRIVER_H
#define VERSUS_IPDRV_TCP_NET_DRIVER_H

#include "../build.h"
#include "../core/memory_allocator.h"
#include "../object/field_hash.h"
#include "../core/name.h"
#include "../core/core_globals.h"
#include "../ubi/ubi_globals.h"
#include "../object/class_flags.h"
#include "../core/windows_sockets.h"
#include "../core/output_device.h"
#include "../engine/engine_globals.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_empty_all.h"
#include "../core/array_add_item_grow.h"
#include "../core/string_free.h"
#include "../core/string_empty.h"
#include "../service/blowfish.h"
#include "../engine/url.h"
#include "tcpip_connection_allocate.h"
#include "../net/network_notify.h"
#include "../script/frame.h"
#include "../object/uclass.h"

// Room for Slack items. The array never gives its memory back here.
template<class T> inline void TArray<T>::Empty(INT Slack)
{
    ArrayNum = 0;
    if (ArrayMax != Slack) {
        ArrayMax = Slack;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * sizeof(T), L"FArray::Empty");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
    }
}

inline UBOOL operator==(const sockaddr_in &A, const sockaddr_in &B)
{
    return A.sin_addr.s_addr == B.sin_addr.s_addr && A.sin_port == B.sin_port
        && A.sin_family == B.sin_family;
}

class FOutputDevice;

double appSeconds();

struct sockaddr;

enum { SOCKET_ERROR = -1, WSAEWOULDBLOCK = 10035, WSAECONNRESET = 10054 };

extern "C" {
int __stdcall recvfrom(SOCKET Socket, char *Buffer, int Length, int Flags, sockaddr *From,
                       int *FromLen);
unsigned short __stdcall ntohs(unsigned short Value);
__declspec(dllimport) int __stdcall WSAGetLastError();
}

FString AddressText(in_addr Addr, INT Port = 0);
extern INT GSocketState_10c74730;       // cleared when the socket fails; name invented

class UFunction;


UObject *__stdcall FindFieldInHash(UState *Struct, FFieldHash *Hash, FName InName);

inline UFunction *UObject::FindFunction(FName InName, UBOOL bGlobal)
{
    if (!GIsScriptable)
        return 0;
    UObject *Found = 0;
    if (StateFrame && StateFrame->StateNode && !bGlobal)
        Found = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash, InName);
    if (!Found)
        Found = FindFieldInHash(Class, &Class->FieldHash, InName);
    return Found && (Found->Class->ClassFlags & CLASS_IsAUFunction) ? (UFunction *)Found : 0;
}

// One of the eight objects that hear a connection's voice data.
class UVoiceListener : public UObject {
public:
      virtual void VirtualSlot22();
    virtual void VirtualSlot23(); virtual void VirtualSlot24(); virtual void VirtualSlot25();
    virtual void VirtualSlot26(); virtual void VirtualSlot27(); virtual void VirtualSlot28();
    virtual void VirtualSlot29(); virtual void VirtualSlot30(); virtual void VirtualSlot31();
    virtual void VirtualSlot32(); virtual void VirtualSlot33(); virtual void VirtualSlot34();
    virtual void VirtualSlot35(); virtual void VirtualSlot36(); virtual void VirtualSlot37();
    virtual void VirtualSlot38(); virtual void VirtualSlot39(); virtual void VirtualSlot40();
    virtual void VirtualSlot41(); virtual void VirtualSlot42(); virtual void VirtualSlot43();
    virtual void VirtualSlot44(); virtual void VirtualSlot45(); virtual void VirtualSlot46();
    virtual void VirtualSlot47(); virtual void VirtualSlot48(); virtual void VirtualSlot49();
    virtual void VirtualSlot50(); virtual void VirtualSlot51(); virtual void VirtualSlot52();
    virtual void VirtualSlot53(); virtual void VirtualSlot54(); virtual void VirtualSlot55();
    virtual void VirtualSlot56(); virtual void VirtualSlot57(); virtual void VirtualSlot58();
    virtual void VirtualSlot59(); virtual void VirtualSlot60(); virtual void VirtualSlot61();
    virtual void VirtualSlot62(); virtual void VirtualSlot63(); virtual void VirtualSlot64();
    virtual void VirtualSlot65(); virtual void VirtualSlot66(); virtual void VirtualSlot67();
    virtual void VirtualSlot68(); virtual void VirtualSlot69(); virtual void VirtualSlot70();
    virtual void VirtualSlot71(); virtual void VirtualSlot72(); virtual void VirtualSlot73();
    virtual void VirtualSlot74(); virtual void VirtualSlot75(); virtual void VirtualSlot76();
    virtual void VirtualSlot77(); virtual void VirtualSlot78(); virtual void VirtualSlot79();
    virtual UBOOL VirtualSlot80();
};

#pragma pack(push, 4)

#pragma pack(pop)

enum { ACCEPTC_Accept = 1 };

struct FUbiHolePacket;

class FUbiClient {
public:
    void PacketReceived(const FUbiHolePacket *Packet, INT Size, UNetConnection *Connection,
        const sockaddr_in *Sender);
};

class UGameServiceSubsystem {
public:
    BYTE        unk_0[0x30];
    FUbiClient *Client;
};

#include "../engine/running_engine.h"

#endif // VERSUS_TCP_NET_DRIVER_H
