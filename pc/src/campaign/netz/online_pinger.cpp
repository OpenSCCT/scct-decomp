// online_pinger.cpp -- COnlinePinger, which times the hosts of the listed rooms with ICMP echoes
//
// All names are invented; the layout of an echo is that of ICMP.
#include "online_pinger.h"
#include "../core/app_memory.h"
#include "../core/cycle_seconds.h"
#include "../ubi/socket.h"
#include <string.h>

enum { SOCK_RAW = 3, IPPROTO_ICMP = 1, ICMP_ECHO = 8, ICMP_ECHOREPLY = 0 };

extern "C" {
__declspec(dllimport) DWORD __stdcall GetCurrentProcessId();
__declspec(dllimport) unsigned long __stdcall inet_addr(const char *Text);
}

// The first byte of a packet as the socket gives it.
struct FPacketHead {
    DWORD HeaderLength : 4;                 // in words
    DWORD Version : 4;
};

// The head of an echo with the time it carries. The rest is filler.
struct FPingEcho {
    BYTE Type;                              // 0x0
    BYTE Code;                              // 0x1
    _WORD Checksum;                         // 0x2
    _WORD Id;                               // 0x4
    _WORD Sequence;                         // 0x6
    DWORD SendTime;                         // 0x8
    BYTE Filler[32];                        // 0xc
};

_WORD InternetChecksum(const _WORD *Data, INT Length);          // 0x21a280

static _WORD GNextPingSequence;             // 0x111c22c4

// GetMilliseconds: the processor's clock in milliseconds.
DWORD GetMilliseconds()
{
    return (DWORD)(appCycleSeconds() * 1000.0);
}

// MakeEcho: fills in an echo of Size bytes with the next sequence number.
void MakeEcho(FPingEcho *Echo, INT Size)
{
    Echo->Type = ICMP_ECHO;
    Echo->Code = 0;
    Echo->Id = (_WORD)GetCurrentProcessId();
    Echo->Sequence = GNextPingSequence++;
    Echo->SendTime = GetMilliseconds();
    memset(Echo->Filler, 'E', Size - 12);
    Echo->Checksum = InternetChecksum((_WORD *)Echo, Size);
}

// COnlinePinger::Send: asks a host that has not been asked for ten seconds.
void COnlinePinger::Send(FOnlinePing *Ping)
{
    if (NumSendsLeft && Socket != INVALID_SOCKET) {
        if (GetMilliseconds() - Ping->SendTime > 10000 && Ping->NumFailures <= PING_MaxAttempts) {
            sockaddr_in To;
            memset(&To, 0, sizeof(To));
            To.sin_addr.s_addr = inet_addr(Ping->Address);
            To.sin_family = AF_INET;
            char Packet[0x400];
            appMemset(Packet, 0, sizeof(Packet));
            MakeEcho((FPingEcho *)Packet, sizeof(FPingEcho));
            Ping->SendTime = ((FPingEcho *)Packet)->SendTime;
            Ping->Sequence = ((FPingEcho *)Packet)->Sequence;
            NumSendsLeft--;
            if (sendto(Socket, Packet, sizeof(FPingEcho), 0, (sockaddr *)&To, sizeof(To)) == SOCKET_ERROR &&
                WSAGetLastError() != WSAEWOULDBLOCK) {
                closesocket(Socket);
                Socket = INVALID_SOCKET;
            }
        }
    }
}

// COnlinePinger::Check: takes the answer of a host, or gives it up after a second.
void COnlinePinger::Check(FOnlinePing *Ping)
{
    if (Ping->Sequence == 0) {
        return;
    }
    for (INT i = 0; i < NumReplies; i++) {
        if (Replies[i].Sequence == Ping->Sequence) {
            Ping->Ping = Replies[i].ReceiveTime - Replies[i].SendTime;
            Ping->Sequence = 0;
            return;
        }
    }
    if (GetMilliseconds() - Ping->SendTime > PING_Unknown) {
        Ping->Ping = PING_Unknown;
        Ping->NumFailures++;
        Ping->Sequence = 0;
    }
}

// COnlinePinger::Open: makes the socket if there is none.
SOCKET COnlinePinger::Open()
{
    if (Socket == INVALID_SOCKET) {
        Socket = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
        if (Socket != INVALID_SOCKET) {
            unsigned long bNonBlocking = 1;
            if (ioctlsocket(Socket, FIONBIO, &bNonBlocking) < 0) {
                closesocket(Socket);
                Socket = INVALID_SOCKET;
            }
        }
    }
    return Socket;
}

// COnlinePinger::COnlinePinger
COnlinePinger::COnlinePinger()
{
    Socket = INVALID_SOCKET;
    NumReplies = 0;
    NumSendsLeft = 5;
}

// COnlinePinger::~COnlinePinger
COnlinePinger::~COnlinePinger()
{
    if (Socket != INVALID_SOCKET) {
        closesocket(Socket);
    }
}

// COnlinePinger::Receive: keeps the answers to our echoes. False when there is no socket any more.
bool COnlinePinger::Receive()
{
    if ((INT)Open() < 0) {
        return false;
    }
    DWORD Now = GetMilliseconds();
    sockaddr_in From;
    INT FromSize = sizeof(From);
    bool bMore = true;
    INT i = 0;
    while (bMore && i < 20) {
        char Packet[0x400];
        memset(Packet, 0, sizeof(Packet));
        if (recvfrom(Socket, Packet, sizeof(Packet), 0, (sockaddr *)&From, &FromSize) == SOCKET_ERROR) {
            if (WSAGetLastError() != WSAEWOULDBLOCK) {
                return false;
            }
            bMore = false;
            continue;
        }
        _WORD HeaderSize = ((FPacketHead *)Packet)->HeaderLength * 4;
        FPingEcho *Echo = (FPingEcho *)(Packet + HeaderSize);
        if (Echo->Type == ICMP_ECHOREPLY && Echo->Id == (_WORD)GetCurrentProcessId()) {
            Replies[NumReplies].SendTime = Echo->SendTime;
            Replies[NumReplies].ReceiveTime = Now;
            Replies[NumReplies].Sequence = Echo->Sequence;
            NumReplies++;
        }
        i++;
    }
    return true;
}

// FOnlinePing::SetAddress: starts over with another host.
void FOnlinePing::SetAddress(const char *InAddress)
{
    NumFailures = 0;
    Sequence = 0;
    SendTime = 0;
    Ping = PING_Unknown;
    strncpy(Address, InAddress, 15);
}
