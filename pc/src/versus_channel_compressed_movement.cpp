// versus_channel_compressed_movement.cpp -- an actor's location and rotation in a bunch
//
// The compressed forms of a rotator (0xdf840) and of a vector (0xdf930), with the function that
// replicates an actor's first location and rotation (0xdfab0). Its name is invented.
#include "versus_actor_channel.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);
extern const BYTE CeilLogTable_12050[256];

inline INT appRound(FLOAT F) { return (INT)floor(F + 0.5f); }
template <class T> inline T Abs(const T A) { return (A >= (T)0) ? A : -A; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template <class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X < High ? X : High;
}

// appCeilLogTwo, 0x12050
__declspec(noinline) BYTE appCeilLogTwo(DWORD Arg)
{
    if (--Arg == (DWORD)-1)
        return 0;
    BYTE Shift = Arg <= 0x10000 ? (Arg <= 0x100 ? 0 : 8) : (Arg <= 0x1000000 ? 16 : 24);
    return Shift + CeilLogTable_12050[Arg >> Shift];
}

// SerializeCompressedRotator: each axis is a flag and, unless it is zero, one byte
__declspec(noinline) void SerializeCompressedRotator(FArchive &Ar, FRotator &R)
{
    BYTE BytePitch = R.Pitch >> 8;
    BYTE ByteYaw = R.Yaw >> 8;
    BYTE ByteRoll = R.Roll >> 8;

    BYTE B = (BytePitch != 0);
    Ar.SerializeBits(&B, 1);
    if (B)
        Ar << BytePitch;
    else
        BytePitch = 0;

    B = (ByteYaw != 0);
    Ar.SerializeBits(&B, 1);
    if (B)
        Ar << ByteYaw;
    else
        ByteYaw = 0;

    B = (ByteRoll != 0);
    Ar.SerializeBits(&B, 1);
    if (B)
        Ar << ByteRoll;
    else
        ByteRoll = 0;

    if (Ar.IsLoading())
        R = FRotator(BytePitch << 8, ByteYaw << 8, ByteRoll << 8);
}

// SerializeCompressedVector: whole units, all axes with the bits the largest needs
__declspec(noinline) void SerializeCompressedVector(FArchive &Ar, FVector &V)
{
    INT IntX = appRound(V.X);
    INT IntY = appRound(V.Y);
    INT IntZ = appRound(V.Z);
    DWORD Bits = Clamp<DWORD>(
        appCeilLogTwo(1 + Max(Max(Abs(IntX), Abs(IntY)), Abs(IntZ))), 1, 20) - 1;
    Ar.SerializeInt(Bits, 20);
    INT Bias = 1 << (Bits + 1);
    DWORD MaxValue = 1 << (Bits + 2);
    DWORD DX = IntX + Bias;
    DWORD DY = IntY + Bias;
    DWORD DZ = IntZ + Bias;
    Ar.SerializeInt(DX, MaxValue);
    Ar.SerializeInt(DY, MaxValue);
    Ar.SerializeInt(DZ, MaxValue);
    if (Ar.IsLoading())
        V = FVector((INT)DX - Bias, (INT)DY - Bias, (INT)DZ - Bias);
}

// SerializeInitialMovement: what is sent is also what the other end is known to have
void SerializeInitialMovement(FArchive &Ar, UActorChannel *Channel, FVector &Location,
                              FRotator &Rotation, UBOOL bRotation)
{
    SerializeCompressedVector(Ar, Location);
    if (Channel && Channel->Recent.Num())
        ((AActor *)&Channel->Recent(0))->Location = Location;
    if (bRotation) {
        SerializeCompressedRotator(Ar, Rotation);
        if (Channel && Channel->Recent.Num())
            ((AActor *)&Channel->Recent(0))->Rotation = Rotation;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ChannelMovement(FArchive &Ar, AActor *Actor, UActorChannel *Channel, UBOOL bRotation)
{
    SerializeInitialMovement(Ar, Channel, Actor->Location, Actor->Rotation, bRotation);
}
