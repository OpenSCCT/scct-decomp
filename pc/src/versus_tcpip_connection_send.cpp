// versus_tcpip_connection_send.cpp -- one packet to the other end of a network game
#include "versus_tcp_net_play.h"

extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src,
                                                       unsigned int Count);
void appMemcpy(void *Dest, const void *Src, INT Count);

// FAKEMATCH: the original is a member of the connection (0x10c7d0), which now and then changes the
// key its packets are enciphered with. The class only gives the call the symbol of the recorded
// body in versus_vd5_item_0329.cpp.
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

    BytesSent += Count + 2;
    sendto(Socket, (char *)Buffer, Count + 2 + VoiceSize, 0, (sockaddr *)&RemoteAddr,
           sizeof(RemoteAddr));
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_tcpip_connection_send()
{
    static FString (UTcpipConnection::*Address)() = &UTcpipConnection::LowLevelGetRemoteAddress;
    static void (UTcpipConnection::*Send)(void *, INT) = &UTcpipConnection::LowLevelSend;
    Escape(&Address);
    Escape(&Send);
}
