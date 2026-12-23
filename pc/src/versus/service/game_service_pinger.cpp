// game_service_pinger.cpp -- echo requests to the hosts of the listed game rooms
//
// Class and member names are ours. The packets are ICMP echo requests on a raw socket.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "game_service_room.h"
#include "../core/windows_sockets.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"
#include "../core/array_clear.h"
#include "../core/array_add_item.h"

typedef unsigned int SOCKET;

#define AF_INET 2
#define SOCK_RAW 3
#define IPPROTO_ICMP 1
#define FIONBIO 0x8004667e
#define INVALID_SOCKET ((SOCKET)~0)
#define SOCKET_ERROR (-1)

extern "C" {
int __stdcall WSAStartup(_WORD Version, WSADATA *Data);
int __stdcall WSACleanup();
SOCKET __stdcall socket(int Family, int Type, int Protocol);
int __stdcall closesocket(SOCKET Socket);
int __stdcall ioctlsocket(SOCKET Socket, long Command, DWORD *Argument);
int __stdcall sendto(SOCKET Socket, const char *Buffer, int Length, int Flags,
                     const sockaddr_in *To, int ToLength);
int __stdcall recvfrom(SOCKET Socket, char *Buffer, int Length, int Flags, sockaddr_in *From,
                       int *FromLength);
__declspec(dllimport) DWORD __stdcall GetTickCount();
__declspec(dllimport) DWORD __stdcall GetCurrentProcessId();
void *__cdecl memset(void *Dest, int Value, unsigned int Count);
int __cdecl abs(int Value);
}
#pragma intrinsic(memset, abs)

struct FIcmpHeader {
    BYTE Type;
    BYTE Code;
    _WORD Checksum;
    _WORD Id;
    _WORD Sequence;
    DWORD Timestamp;
};

#define ICMP_ECHO 8
#define ICMP_ECHOREPLY 0
#define PING_PACKET_SIZE 44

struct FPingEntry {
    INT SendTime;
    INT Sequence;                  // -1 while no request is under way
    INT unk_8;
    INT NumTimeouts;
    INT NumFailures;
    INT NumReplies;
    FRoomInfo *Room;
};

class FRoomPinger {
public:
    FRoomPinger(FRoomDirectory *InCache);
    ~FRoomPinger();
    void AddRoom(FRoomInfo *Room);
    void RemoveRoom(FRoomInfo *Room);
    void RemoveRoom(INT GroupId, INT ServerId);
    FPingEntry *FindSequence(INT Sequence, INT &Index);
    void Receive(SOCKET InSocket);
    INT Tick();
    void Send(SOCKET InSocket, INT Index);
    void Restart();

    TArray<FPingEntry> Entries;
    INT Current;
    INT bStopped;
    SOCKET Socket;
    INT unk_18;
    FRoomDirectory *Cache;
};

static INT GPingSequence;

// Checksum: the one's complement sum the internet protocols use.
_WORD Checksum(_WORD *Buffer, INT Size)
{
    DWORD Sum = 0;
    while (Size > 1) {
        Sum += *Buffer++;
        Size -= sizeof(_WORD);
    }
    if (Size)
        Sum += *(BYTE *)Buffer;
    Sum = (Sum >> 16) + (Sum & 0xffff);
    Sum += Sum >> 16;
    return (_WORD)~Sum;
}

// FillEchoRequest: writes an echo request of Size bytes.
void FillEchoRequest(FIcmpHeader *Packet, INT Size)
{
    Packet->Type = ICMP_ECHO;
    Packet->Code = 0;
    Packet->Id = (_WORD)GetCurrentProcessId();
    Packet->Sequence = (_WORD)GPingSequence++;
    Packet->Timestamp = GetTickCount();
    memset(Packet + 1, 'E', Size - sizeof(FIcmpHeader));
    Packet->Checksum = Checksum((_WORD *)Packet, Size);
}

// FRoomPinger::AddRoom
void FRoomPinger::AddRoom(FRoomInfo *Room)
{
    FPingEntry &Entry = Entries(Entries.AddZeroed());
    Entry.Room = Room;
    Room->Ping = ROOM_PING_UNKNOWN;
    Entry.NumTimeouts = 0;
    Entry.NumFailures = 0;
    Entry.NumReplies = 0;
    Entry.SendTime = GetTickCount() - 10000;
    Entry.Sequence = -1;
}

// FRoomPinger::RemoveRoom
void FRoomPinger::RemoveRoom(FRoomInfo *Room)
{
    for (INT i = 0; i < Entries.Num(); i++) {
        if (Entries(i).Room == Room) {
            Entries.Remove(i);
            return;
        }
    }
}

// FRoomPinger::FindSequence: the entry whose request has this sequence number.
FPingEntry *FRoomPinger::FindSequence(INT Sequence, INT &Index)
{
    Index = -1;
    for (INT i = 0; i < Entries.Num(); i++) {
        FPingEntry *Entry = &Entries(i);
        if (Entry->Sequence == Sequence) {
            Index = i;
            return Entry;
        }
    }
    return 0;
}

// FRoomPinger::Receive: takes every reply that has arrived.
void FRoomPinger::Receive(SOCKET InSocket)
{
    char Buffer[1024];
    sockaddr_in From;
    INT Now = GetTickCount();
    while (1) {
        FIcmpHeader *Packet;
        FPingEntry *Entry;
        do {
            INT FromLength = sizeof(From);
            if (recvfrom(InSocket, Buffer, sizeof(Buffer), 0, &From, &FromLength) == SOCKET_ERROR)
                return;
            // guess: the original meant the header length, the low four bits of the first byte
            Packet = (FIcmpHeader *)(Buffer + (*(DWORD *)Buffer & 0xf) * 4);
            INT Index;
            Entry = FindSequence(Packet->Sequence, Index);
        } while (!Entry);
        Entry->Sequence = -1;
        if (Packet->Type == ICMP_ECHOREPLY && Packet->Id == (_WORD)GetCurrentProcessId()) {
            INT Ping = Now - Packet->Timestamp;
            INT OldPing = Entry->Room->Ping;
            if (Ping != OldPing) {
                if (abs(OldPing - Ping) > OldPing >> 1)
                    Entry->NumReplies = 0;
                if (OldPing != ROOM_PING_UNKNOWN)
                    Ping = (Ping + OldPing) >> 1;
                Entry->Room->Ping = Ping;
                Cache->UpdateRoom(Entry->Room, false);
            }
            Entry->NumTimeouts = 0;
            Entry->NumReplies++;
        } else {
            Entry->Room->Ping = ROOM_PING_UNKNOWN;
            Entry->NumReplies = 0;
        }
    }
}

// FRoomPinger::Tick: takes the replies, then sends at most five requests.
INT FRoomPinger::Tick()
{
    if (Entries.Num() == 0)
        return 0;
    Receive(Socket);
    if (Current >= Entries.Num())
        Current = 0;
    DWORD Now = GetTickCount();
    DWORD NumSent = 0;
    for (; Current < Entries.Num(); Current++) {
        if (NumSent >= 5)
            break;
        FPingEntry &Entry = Entries(Current);
        if (Entry.Sequence != -1) {
            if (Now - Entry.SendTime > 2000) {
                Entry.NumTimeouts++;
                Entry.Sequence = -1;
                Entry.NumReplies = 0;
                if (Entry.NumTimeouts < 3) {
                    Send(Socket, Current);
                } else {
                    if (Entry.Room->Ping != ROOM_PING_UNKNOWN) {
                        Entry.Room->Ping = ROOM_PING_UNKNOWN;
                        Cache->UpdateRoom(Entry.Room, false);
                    }
                    Entry.NumTimeouts = 0;
                    Entry.NumFailures++;
                }
            }
        } else {
            bool bSend = Entry.NumFailures < 3;
            INT Delay = 10000;
            if (Entry.Room->NumPlayers == Entry.Room->MaxPlayers) {
                if (Entry.NumReplies != 0)
                    continue;
                Delay = 60000;
            } else if (Entry.Room->GameState == 0) {
                if (Entry.NumReplies != 0)
                    continue;
                Delay = 10000;
            } else if (Entry.NumReplies > 4) {
                Delay = 60000;
            }
            if (bSend && (INT)(Now - Entry.SendTime) > Delay) {
                Send(Socket, Current);
                NumSent++;
            }
        }
    }
    return 0;
}

// FRoomPinger::Send: sends one echo request to the room's host.
void FRoomPinger::Send(SOCKET InSocket, INT Index)
{
    FPingEntry &Entry = Entries(Index);
    char Buffer[1024];
    memset(Buffer, 0, sizeof(Buffer));
    FIcmpHeader *Packet = (FIcmpHeader *)Buffer;
    FillEchoRequest(Packet, PING_PACKET_SIZE);
    Entry.SendTime = Packet->Timestamp;
    Entry.Sequence = Packet->Sequence;
    sockaddr_in To;
    memset(&To, 0, sizeof(To));
    To.sin_addr.s_addr = Entry.Room->HostAddress.Address;
    To.sin_port = Entry.Room->HostAddress.Port;
    To.sin_family = AF_INET;
    sendto(InSocket, Buffer, PING_PACKET_SIZE, 0, &To, sizeof(To));
}

// FRoomPinger::RemoveRoom
void FRoomPinger::RemoveRoom(INT GroupId, INT ServerId)
{
    INT i = 0;
    while (i < Entries.Num()) {
        FPingEntry &Entry = Entries(i);
        if (Entry.Room->GroupId == GroupId && Entry.Room->LobbyId == ServerId)
            Entries.Remove(i);
        else
            i++;
    }
}

// FRoomPinger::Restart: forgets the requests under way, so every room is due at once.
void FRoomPinger::Restart()
{
    bStopped = 0;
    for (INT i = 0; i < Entries.Num(); i++) {
        Entries(i).SendTime = 0;
        Entries(i).Sequence = -1;
    }
}

// FRoomPinger::FRoomPinger
FRoomPinger::FRoomPinger(FRoomDirectory *InCache)
{
    Current = 0;
    bStopped = 0;
    Socket = INVALID_SOCKET;
    unk_18 = -1;
    Cache = InCache;
    WSADATA Data;
    WSAStartup(0x102, &Data);
    Socket = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    DWORD bNonBlocking = 1;
    ioctlsocket(Socket, FIONBIO, &bNonBlocking);
}

// FRoomPinger::~FRoomPinger
FRoomPinger::~FRoomPinger()
{
    closesocket(Socket);
    WSACleanup();
}

// Scaffolding for the link, not part of the unit.
void Driver_Ping(FRoomPinger *Pinger, FRoomInfo *Room, FRoomDirectory *Cache)
{
    FRoomPinger First(Cache);
    FRoomPinger Second(Cache + 1);
    First.AddRoom(Room);
    Second.AddRoom(Room + 1);
    First.RemoveRoom(Room);
    Second.RemoveRoom(Room + 1);
    First.RemoveRoom(1, 2);
    Second.RemoveRoom(3, 4);
    First.Tick();
    Second.Tick();
    First.Restart();
    Second.Restart();
}
