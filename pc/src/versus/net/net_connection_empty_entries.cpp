// Work item 0333: Versus RVA 0x10df70 and 0x10dfb0 (LTCG units).
// 0x10df70 is UNetConnection::PreSend in shape: the bit writer at +0x23c is
// written with WriteInt(OutPacketId, MAX_PACKETID = 0x4000), its bit count
// (word at +0x288 = +0x23c+0x4c) is checked against the packet limit and
// FlushNet (vtable +0x70) is called when the next send would not fit.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/array_empty.h"
#include "../core/containers.h"
#include "../core/array_clear_plain.h"
#include "net_connection.h"


BYTE appCeilLogTwo(DWORD Arg);  // retail 0x12050

// Packet bit writer (layout recovered from WriteInt at 0x220a50).

void UNetConnection::PreSend(INT SizeBits)
{
    if (Out.Num + SizeBits + 1 > MaxPacket)
        FlushNet();
    if (Out.Num == 0)
        Out.WriteInt(OutPacketId, 0x4000);
}

// UNetConnection::PurgeAcks
void UNetConnection::PurgeAcks()
{
    for (INT i = 0; i < ResendAcks.Num(); i++)
        SendAck(ResendAcks(i), 0);
    ResendAcks.Empty(32);
}

// Scaffolding for the link, not part of the unit. WriteInt (retail 0x220a50,
// its own LTCG unit) is defined so the linker gives it the retail convention.
void FBitWriter::WriteInt(DWORD Value, DWORD ValueMax)
{
    if (Num + appCeilLogTwo(ValueMax) > Max) {
        ArIsError = 1;
        return;
    }
    DWORD NewValue = 0;
    for (DWORD Mask = 1; NewValue + Mask < ValueMax && Mask; Mask *= 2, Num++) {
        if (Value & Mask) {
            Buffer(Num >> 3) += GShift[Num & 7];
            NewValue += Mask;
        }
    }
}
void Escape(void *);
void Driver_10df70(UNetConnection *P, INT N) { P->PreSend(N); }
void Driver_10df70_b(UNetConnection *P, INT N) { P->PreSend(N * 2); P->FlushNet(); }
void Driver_10df70_c(UNetConnection *P) { P->PreSend(4); P->InitOut(); }
void Driver_10df70_d(UNetConnection *P, INT N) { P->SendAck(N, 0); P->PreSend(N + 9); }
void Driver_10dfb0(UNetConnection *P) { Escape(&GMalloc); P->PurgeAcks(); P->PurgeAcks(); }
