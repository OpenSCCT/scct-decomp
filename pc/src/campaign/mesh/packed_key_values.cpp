// packed_key_values.cpp -- vectors and turns that animations and vertices keep in a few bytes
//
// The names of the structures and of the functions are invented.
#include "../core/archive.h"
#include "../math/core_math.h"

// VIEW: part of FCompressedPosition, to be joined with mesh/analog_track.h. Retail keeps both functions out of line.
struct FCompressedPosition {
    short X;
    short Y;
    short Z;

    FCompressedPosition(const FVector &Position);
    FVector Unpack() const;
};

// FCompressedPosition::FCompressedPosition: a position in hundredths
FCompressedPosition::FCompressedPosition(const FVector &Position)
{
    X = (INT)(Position.X * 100.f);
    Y = (INT)(Position.Y * 100.f);
    Z = (INT)(Position.Z * 100.f);
}

// FCompressedPosition::Unpack: the position in units
FVector FCompressedPosition::Unpack() const
{
    return FVector(X * 0.01f, Y * 0.01f, Z * 0.01f);
}

// operator<<: the three parts of a position in hundredths
FArchive &operator<<(FArchive &Ar, FCompressedPosition &Position)
{
    return Ar << Position.X << Position.Y << Position.Z;
}

// A turn with all four parts in 16 bits each
struct FShortQuat {
    short X;
    short Y;
    short Z;
    short W;

    FQuat Unpack() const;
};

// FShortQuat::Unpack: the turn with parts of -1..1
FQuat FShortQuat::Unpack() const
{
    return FQuat(X * (1.f / 32767.f), Y * (1.f / 32767.f), Z * (1.f / 32767.f), W * (1.f / 32767.f));
}

// UnpackNormal: a direction out of three bytes, the highest first
FVector UnpackNormal(DWORD Packed)
{
    return FVector(((INT)((Packed >> 16) & 0xff) - 128) * (1.f / 127.f), ((INT)((Packed >> 8) & 0xff) - 128) * (1.f / 127.f),
                   ((INT)(Packed & 0xff) - 128) * (1.f / 127.f));
}
