// tcpip_connection.cpp -- IpDrv.TcpipConnection, one end of a network game
#include "tcpip_connection.h"
#include "tcpip_connection_allocate.h"
#include "ipdrv_net_classes.h"
#include "../service/blowfish.h"

enum { MAX_PACKET = 0x440 };

extern "C" int __stdcall sendto(SOCKET Socket, const char *Data, int Length, int Flags,
                                const sockaddr *To, int ToLength);

extern "C" __declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);
extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src,
                                                       unsigned int Count);
void appMemcpy(void *Dest, const void *Src, INT Count);

inline INT Num(const FString &Text) { return Text.ArrayNum; }

// UTcpipConnection::InternalConstructor
void UTcpipConnection::InternalConstructor(void *X)
{
    ::new ((EInternal *)X) UTcpipConnection;
}

// UTcpipConnection::UTcpipConnection: a host given as four numbers is used as it is, any other
// name is looked up.
UTcpipConnection::UTcpipConnection(SOCKET InSocket, UNetDriver *InDriver, sockaddr_in InRemoteAddr,
    EConnectionState InState, UBOOL InOpenedLocally, const FURL &InURL)
    : UNetConnection(InDriver, InURL), RemoteAddr(InRemoteAddr), Socket(InSocket),
      OpenedLocally(InOpenedLocally)
{
    State = InState;
    MaxPacket = 0x2000;
    PacketOverhead = 0x20;
    OpenTime = appSeconds();
    InitOut();

    if (InOpenedLocally) {
        const TCHAR *Text = *InURL.Host;
        INT i;
        for (i = 0; i < 4; i++) {
            if (!Text || *Text < '0' || *Text > '9')
                break;
            Text = wcschr(Text, '.');
            if (Text)
                Text++;
        }
        if (i == 4 && !Text)
            RemoteAddr.sin_addr.S_un.S_addr = inet_addr(appToAnsi(*InURL.Host));
        else
            ResolveInfo = new FResolveInfo(*InURL.Host);
    }
}

// FAKEMATCH: the original is a member of the connection (0x10c7d0), which now and then changes the
// key its packets are enciphered with. The class only gives the call the symbol of the recorded
// body in net/net_connection_tick_2.cpp.
class UnnamedClass_10c760 {
public:
    void Tick();
};

// UTcpipConnection::LowLevelGetRemoteAddress
FString UTcpipConnection::LowLevelGetRemoteAddress()
{
    return AddressText(RemoteAddr.sin_addr, ntohs(RemoteAddr.sin_port));
}

// UTcpipConnection::LowLevelSend: a packet is a length, that many enciphered bytes with the number
// of their key, and as much voice data as still fits.
void UTcpipConnection::LowLevelSend(void *Data, INT Count)
{
    if (ResolveInfo) {
        if (!ResolveInfo->Resolved())
            return;
        if (ResolveInfo->GetError()) {
            Driver->ServerConnection->State = USOCK_Closed;
            delete ResolveInfo;
            ResolveInfo = 0;
            return;
        }
        RemoteAddr.sin_addr = ResolveInfo->Addr;
        delete ResolveInfo;
        ResolveInfo = 0;
    }

    BYTE Buffer[MAX_PACKET];
    Buffer[2 + Count] = CipherKeys[CurrentCipher];
    BlowfishEncrypt(&Ciphers[CurrentCipher], (BYTE *)Data, Count, Buffer + 2);
    Count++;
    if (!Driver->ServerConnection)
        ((UnnamedClass_10c760 *)this)->Tick();
    *(_WORD *)Buffer = Count;

    INT VoiceSize = 0;
    if (VoiceCount > 0) {
        BYTE *Voice = VoiceData;
        INT Room = MAX_PACKET - 2 - Count;
        BYTE *Out = Buffer + 2 + Count;
        while (VoiceCount) {
            INT Size = *Voice;
            if (Room < Size)
                break;
            appMemcpy(Out, Voice + 1, Size);
            VoiceSize += Size;
            Out += Size;
            Voice += Size + 1;
            VoiceCount -= Size + 1;
            Room -= Size;
        }
        if (VoiceSize > 0 && VoiceCount)
            memmove(VoiceData, Voice, VoiceCount);
    }

    OutVoiceAcc += Count + 2;
    sendto(Socket, (char *)Buffer, Count + 2 + VoiceSize, 0, (sockaddr *)&RemoteAddr,
           sizeof(RemoteAddr));
}

// Scaffolding for the link, not part of the units.
void Escape(void *Address);

typedef void (*FInternalConstructor)(void *X);
FInternalConstructor GConnectionConstructor;

void Driver_tcpip_connection_constructor()
{
    GConnectionConstructor = UTcpipConnection::InternalConstructor;
}

#pragma auto_inline(off)
#pragma inline_depth(0)
void Driver_TcpipConnectionNew()
{
    Escape(UTcpipConnection::operator new(0, UObject::GObjTransientPkg));
    Escape(UTcpipConnection::operator new(0, UObject::GObjTransientPkg));
}
#pragma inline_depth()
#pragma auto_inline(on)

void Driver_TcpipConnection(UNetDriver *NetDriver, SOCKET *Sockets, sockaddr_in *Addrs, FURL *URLs)
{
    Escape(new (UObject::GObjTransientPkg) UTcpipConnection(Sockets[0], NetDriver, Addrs[0], USOCK_Pending,
        1, URLs[0]));
    Escape(new (UObject::GObjTransientPkg) UTcpipConnection(Sockets[1], NetDriver, Addrs[1], USOCK_Open,
        0, URLs[1]));
    Escape(&GMalloc);
}

void Driver_tcpip_connection_send()
{
    static UTcpipConnection Connection;
    Escape(&Connection);
}
