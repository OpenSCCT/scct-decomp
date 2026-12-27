#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../math/fast_math_tables.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);

inline INT appRound(FLOAT F) { return (INT)floor(F + 0.5f); }
template<class T> inline T Abs(const T A) { return (A >= (T)0) ? A : -A; }
template<class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template<class T> inline T Clamp(const T X, const T Min, const T Max) { return X < Min ? Min : X < Max ? X : Max; }

// Retail 0x12050 (published as CeilLog2_12050); defined here so the LTCG
// link gives it its retail register convention (argument in EDX).
__declspec(noinline) BYTE appCeilLogTwo(DWORD Arg)
{
    if (--Arg == (DWORD)-1)
        return 0;
    BYTE Shift = Arg <= 0x10000 ? (Arg <= 0x100 ? 0 : 8) : (Arg <= 0x1000000 ? 16 : 24);
    return Shift + GCeilLogTable[Arg >> Shift];
}

// RVA 0xdf840: UE2 FRotator::SerializeCompressed shape (free function to
// match the vector one). Near: the linker passes Ar in ESI here, retail in EAX.
__declspec(noinline) void SerializeCompressedRotator(FArchive& Ar, FRotator& R)
{
    BYTE BytePitch = R.Pitch >> 8;
    BYTE ByteYaw = R.Yaw >> 8;
    BYTE ByteRoll = R.Roll >> 8;

    BYTE B = (BytePitch != 0);
    Ar.SerializeBits(&B, 1);
    if (B) Ar << BytePitch; else BytePitch = 0;

    B = (ByteYaw != 0);
    Ar.SerializeBits(&B, 1);
    if (B) Ar << ByteYaw; else ByteYaw = 0;

    B = (ByteRoll != 0);
    Ar.SerializeBits(&B, 1);
    if (B) Ar << ByteRoll; else ByteRoll = 0;

    if (Ar.IsLoading())
    {
        R.Pitch = BytePitch << 8;
        R.Yaw = ByteYaw << 8;
        R.Roll = ByteRoll << 8;
    }
}

// RVA 0xdf930: UE2 FVector::SerializeCompressed shape, written as a free
// function: retail is caller-pop with the vector on the stack, which a
// member function under LTCG does not give (it becomes ret 4).
__declspec(noinline) void SerializeCompressedVector(FArchive& Ar, FVector& V)
{
    INT IntX = appRound(V.X);
    INT IntY = appRound(V.Y);
    INT IntZ = appRound(V.Z);
    DWORD Bits = Clamp<DWORD>(appCeilLogTwo(1 + Max(Max(Abs(IntX), Abs(IntY)), Abs(IntZ))), 1, 20) - 1;
    Ar.SerializeInt(Bits, 20);
    INT Bias = 1 << (Bits + 1);
    DWORD Max = 1 << (Bits + 2);
    DWORD DX = IntX + Bias;
    DWORD DY = IntY + Bias;
    DWORD DZ = IntZ + Bias;
    Ar.SerializeInt(DX, Max);
    Ar.SerializeInt(DY, Max);
    Ar.SerializeInt(DZ, Max);
    if (Ar.IsLoading())
        V = FVector((INT)DX - Bias, (INT)DY - Bias, (INT)DZ - Bias);
}

// RVA 0xdfab0: neutral names. Serializes a compressed location and,
// optionally, rotation, mirroring them into a recorder's state block.
struct UnnamedState_dfab0
{
    char unk_0[0x80];
    FVector Location;                   // +0x80
    char unk_8c[0xe0 - 0x8c];
    FRotator Rotation;                  // +0xe0
};
struct UnnamedRecorder_dfab0
{
    char unk_0[0x8c];
    UnnamedState_dfab0* State;          // +0x8c
    UBOOL bActive;                      // +0x90
};

__declspec(noinline) void SerializeMovement_dfab0(FArchive& Ar, FRotator& Rotation, UnnamedRecorder_dfab0* Recorder, FVector& Location, UBOOL bRotation)
{
    SerializeCompressedVector(Ar, Location);
    if (Recorder && Recorder->bActive)
        Recorder->State->Location = Location;
    if (bRotation)
    {
        SerializeCompressedRotator(Ar, Rotation);
        if (Recorder && Recorder->bActive)
            Recorder->State->Rotation = Rotation;
    }
}

// RVA 0xdfb30: neutral names; the node and its link share the UObject flag
// word at +0x1c (bit 1 tested on the link, bit 23 = pending, bit 31 cleared
// on relink). Index at +4 compared against INDEX_NONE.
class UnnamedNode_dfb30
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08();
    virtual void Refresh();             // slot 9
    INT Index;                          // +0x04
    char unk_8[0x14];
    DWORD Flags;                        // +0x1c
    char unk_20[0x08];
    UnnamedNode_dfb30* Link;            // +0x28
};
class UnnamedOwner_dfb30;

__declspec(noinline) UBOOL RelinkNode_dfb30(UnnamedNode_dfb30* Node)
{
    UnnamedNode_dfb30* Link = Node->Link;
    if (Link && (Link->Flags & 2))
    {
        Node->Flags &= ~0x800000;
        if (Link->Index != -1 && !(Link->Flags & 0x800000))
        {
            Link->Flags = (Link->Flags & 0x7f7fffff) | 0x800000;
            Link->Refresh();
            return 1;
        }
        Node->Flags |= 0x800000;
    }
    return 0;
}

// Scaffolding for the links, not part of the units.
class UChannel;
void Escape(void*);
inline void* operator new(unsigned int, void* Mem) { return Mem; }
void Driver_dfb90(UChannel* C, void*) { Escape(C); }
INT Driver_dfb30(UnnamedOwner_dfb30* Owner, UnnamedNode_dfb30* Node) { return RelinkNode_dfb30(Node); }
void Driver_dfab0(FArchive& Ar, FRotator& Rotation, UnnamedRecorder_dfab0* Recorder, FVector& Location, UBOOL bRotation)
{
    SerializeMovement_dfab0(Ar, Rotation, Recorder, Location, bRotation);
}
