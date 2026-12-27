// tcp_net_driver_link.cpp -- what the driver's tick calls, linked in as context
//
// Never a unit of its own. The bodies follow retail 0x185800, 0x185930,
// 0x185e90 and 0x133490, so that the caller their arguments in the registers retail uses.
#include "tcp_net_driver.h"

// Blowfish: the last sixteen rounds run backwards.
__declspec(noinline) void BlowfishDecryptBlock(FBlowfish *Slot, DWORD *Left, DWORD *Right)
{
    DWORD Xl = *Left;
    DWORD Xr = *Right;
    for (INT i = 17; i > 1; i--) {
        Xl ^= Slot->P[i];
        DWORD Value = Xl;
        _WORD D = (_WORD)(Value & 0xff);
        Value >>= 8;
        _WORD C = (_WORD)(Value & 0xff);
        Value >>= 8;
        DWORD B = Value & 0xff;
        Value >>= 8;
        DWORD A = Value & 0xff;
        DWORD Mix = ((Slot->S[0][A] + Slot->S[1][B]) ^ Slot->S[2][C])
            + Slot->S[3][D];
        Mix ^= Xr;
        Xr = Xl;
        Xl = Mix;
    }
    DWORD Last = Xl;
    Xl = Xr;
    Xr = Last;
    Xr ^= Slot->P[1];
    Xl ^= Slot->P[0];
    *Left = Xl;
    *Right = Xr;
}
extern "C" void *__cdecl _alloca(unsigned int Size);
void CopyBytes(void *Dest, const void *Source, INT Count);

__declspec(noinline) void BlowfishSetKey(FBlowfish *Slot, const void *Key, INT KeyLength)
{
    if (KeyLength > 0x48)
        KeyLength = 0x48;
    BYTE *Copy = (BYTE *)_alloca(KeyLength);
    CopyBytes(Copy, Key, KeyLength);
    BlowfishInit(Slot, Copy, KeyLength);
}

__declspec(noinline) void BlowfishDecrypt(FBlowfish *Slot, BYTE *Data, INT Count)
{
    INT Whole = Count & ~7;
    BYTE *Pad = Data;
    if (!Whole)
        Pad = (BYTE *)Slot;
    for (INT i = Whole; i < Count; i++)
        Data[i] ^= Pad[i - Whole];
    DWORD *Block = (DWORD *)Data;
    for (INT j = 0; j < Whole; j += 8, Block += 2) {
        DWORD Left = Block[0];
        DWORD Right = Block[1];
        BlowfishDecryptBlock(Slot, &Left, &Right);
        Block[0] = Left;
        Block[1] = Right;
    }
}

FString PrintAddress(in_addr Addr);
FString PrintPort(INT Port);
void Append(FString &Text, const FString &More);

__declspec(noinline) FString AddressText(in_addr Addr, INT Port)
{
    FString Text = PrintAddress(Addr);
    if (Port)
        Append(Text, PrintPort(Port));
    return Text;
}

__declspec(noinline) FURL::FURL(const TCHAR *Filename)
    : Protocol(DefaultProtocol), Host(DefaultHost), Port(DefaultPort),
      Map(Filename ? FString(Filename) : DefaultMap), Portal(DefaultPortal), Valid(1)
{
}
