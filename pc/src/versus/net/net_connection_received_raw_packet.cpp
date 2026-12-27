// Work item 0331: UNetConnection::InitOut (0x10d580) and
// UNetConnection::ReceivedRawPacket (0x10d5f0). Names inferred from the
// UE2 shape of the code (FBitWriter/FBitReader temporaries built from
// MaxPacket and the raw packet, InByteAcc/InPktAcc counters). This object was
// built with LTCG; the callees FBitWriter::FBitWriter, FBitReader::FBitReader,
// FBitReader::~FBitReader and UNetConnection::ReceivedPacket take `this` on the
// stack in retail, written here as __stdcall members.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "../core/containers.h"
#include "../core/array_assign.h"
#include "../core/array_new.h"
#include "../ipdrv/tcp_net_classes.h"

void *appMemcpy(void *Dest, const void *Src, INT Count);

#pragma auto_inline(off)
FBitWriter &FBitWriter::operator=(const FBitWriter &Other)
{
    Buffer = Other.Buffer;
    Num = Other.Num;
    Max = Other.Max;
    return *this;
}
#pragma auto_inline(on)

void UNetConnection::InitOut()
{
    Out = FBitWriter(MaxPacket);
}

void UNetConnection::ReceivedRawPacket(void *InData, INT Count)
{
    BYTE *Data = (BYTE *)InData;
    InByteAcc += Count + PacketOverhead;
    InPktAcc++;
    if (Count > 0)
    {
        BYTE LastByte = Data[Count - 1];
        if (LastByte)
        {
            INT BitSize = Count * 8 - 1;
            while (!(LastByte & 0x80))
            {
                LastByte *= 2;
                BitSize--;
            }
            FBitReader Reader(Data, BitSize);
            ReceivedPacket(Reader);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Ext(void *, INT);
#pragma auto_inline(off)
FBitWriter::FBitWriter(INT InMaxBits)
{
    INT Bytes = (InMaxBits + 7) >> 3;
    for (INT i = 0; i < Bytes; i++) Ext(this, i * InMaxBits + Bytes);
    Ext(&Buffer, Bytes); Num = 0; Max = (_WORD)InMaxBits;
    Ext(Buffer.Data, Buffer.ArrayNum + Bytes);
}
FBitReader::FBitReader(BYTE *Src, INT CountBits)
{
    INT Bytes = (CountBits + 7) >> 3;
    for (INT i = 0; i < Bytes; i++) Ext(Src + i, i * CountBits + Bytes);
    Ext(&Buffer, Bytes); Num = (_WORD)CountBits; Pos = 0;
    Ext(Src, Buffer.ArrayNum + Bytes);
}
FBitReader::~FBitReader() { Ext(this, 0); }
void UNetConnection::ReceivedPacket(FBitReader &Reader)
{
    INT I = Reader.Num, J = Reader.Pos, K = MaxPacket, L = InPktAcc;
    do {
        Ext(this, I + K); Ext(&Reader, J * L); Ext(&Out, I * K + L);
        I += J; J ^= K; K -= L; L += I;
    } while (I < K * J);
}
#pragma auto_inline(on)
void Driver_10d580(UNetConnection *C) { ((UTcpipConnection *)C)->UTcpipConnection::UTcpipConnection(); Escape(C); }
void Driver_10d5f0(UNetConnection *C, void *D, INT N) { C->ReceivedRawPacket(D, N); }
