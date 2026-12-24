// compressed_quat.cpp -- the turns of bones as animations store them
#include "compressed_quat.h"
#include "../math/app_math.h"

// One part of a turn in 10 and in 15 bits. The names are invented.
inline INT PackPart10(FLOAT Part)
{
    return (INT)((Part + QUAT_PART_MAX) * (1024 / (2 * QUAT_PART_MAX))) & 1023;
}
inline INT PackPart15(FLOAT Part)
{
    return (INT)((Part + QUAT_PART_MAX) * (32768 / (2 * QUAT_PART_MAX))) & 0x7fff;
}

inline FLOAT UnpackPart10(DWORD Part)
{
    return Part * (2 * QUAT_PART_MAX / 1024) - QUAT_PART_MAX;
}

// FCompressedQuat32::FCompressedQuat32: packs a turn into 32 bits
FCompressedQuat32::FCompressedQuat32(const FQuat &Quat)
{
    FQuat Unit = Quat;
    Unit.Normalize();
    if (Abs(Quat.X) > Abs(Quat.Y) &&
        Abs(Quat.X) > Abs(Quat.Z) &&
        Abs(Quat.X) > Abs(Quat.W)) {
        if (Quat.X < 0.f) {
            Unit.X = 0.f - Unit.X;
            Unit.Y = 0.f - Unit.Y;
            Unit.Z = 0.f - Unit.Z;
            Unit.W = 0.f - Unit.W;
        }
        Packed = PackPart10(Unit.Y) << 20 | PackPart10(Unit.Z) << 10 | PackPart10(Unit.W);
    } else if (Abs(Quat.Y) > Abs(Quat.X) &&
        Abs(Quat.Y) > Abs(Quat.Z) &&
        Abs(Quat.Y) > Abs(Quat.W)) {
        if (Quat.Y < 0.f) {
            Unit.X = 0.f - Unit.X;
            Unit.Y = 0.f - Unit.Y;
            Unit.Z = 0.f - Unit.Z;
            Unit.W = 0.f - Unit.W;
        }
        Packed = 1 << 30 | PackPart10(Unit.X) << 20 | PackPart10(Unit.Z) << 10 | PackPart10(Unit.W);
    } else if (Abs(Quat.Z) > Abs(Quat.X) &&
        Abs(Quat.Z) > Abs(Quat.Y) &&
        Abs(Quat.Z) > Abs(Quat.W)) {
        if (Quat.Z < 0.f) {
            Unit.X = 0.f - Unit.X;
            Unit.Y = 0.f - Unit.Y;
            Unit.Z = 0.f - Unit.Z;
            Unit.W = 0.f - Unit.W;
        }
        Packed = 2 << 30 | PackPart10(Unit.X) << 20 | PackPart10(Unit.Y) << 10 | PackPart10(Unit.W);
    } else {
        if (Quat.W < 0.f) {
            Unit.X = 0.f - Unit.X;
            Unit.Y = 0.f - Unit.Y;
            Unit.Z = 0.f - Unit.Z;
            Unit.W = 0.f - Unit.W;
        }
        Packed = 3 << 30 | PackPart10(Unit.X) << 20 | PackPart10(Unit.Y) << 10 | PackPart10(Unit.Z);
    }
}

// FCompressedQuat48::FCompressedQuat48: packs a turn into 48 bits
FCompressedQuat48::FCompressedQuat48(const FQuat &Quat)
{
    Parts[0] = 0;
    Parts[1] = 0;
    Parts[2] = 0;
    FQuat Unit = Quat;
    Unit.Normalize();
    if (Abs(Quat.X) > Abs(Quat.Y) &&
        Abs(Quat.X) > Abs(Quat.Z) &&
        Abs(Quat.X) > Abs(Quat.W)) {
        if (Quat.X < 0.f) {
            Unit.X = 0.f - Unit.X;
            Unit.Y = 0.f - Unit.Y;
            Unit.Z = 0.f - Unit.Z;
            Unit.W = 0.f - Unit.W;
        }
        Parts[0] |= PackPart15(Unit.Y);
        Parts[1] |= PackPart15(Unit.Z);
        Parts[2] |= PackPart15(Unit.W);
    } else if (Abs(Quat.Y) > Abs(Quat.X) &&
        Abs(Quat.Y) > Abs(Quat.Z) &&
        Abs(Quat.Y) > Abs(Quat.W)) {
        if (Quat.Y < 0.f) {
            Unit.X = 0.f - Unit.X;
            Unit.Y = 0.f - Unit.Y;
            Unit.Z = 0.f - Unit.Z;
            Unit.W = 0.f - Unit.W;
        }
        Parts[0] |= PackPart15(Unit.X) | 0x8000;
        Parts[1] |= PackPart15(Unit.Z);
        Parts[2] |= PackPart15(Unit.W);
    } else if (Abs(Quat.Z) > Abs(Quat.X) &&
        Abs(Quat.Z) > Abs(Quat.Y) &&
        Abs(Quat.Z) > Abs(Quat.W)) {
        if (Quat.Z < 0.f) {
            Unit.X = 0.f - Unit.X;
            Unit.Y = 0.f - Unit.Y;
            Unit.Z = 0.f - Unit.Z;
            Unit.W = 0.f - Unit.W;
        }
        Parts[0] |= PackPart15(Unit.X);
        Parts[1] |= PackPart15(Unit.Y) | 0x8000;
        Parts[2] |= PackPart15(Unit.W);
    } else {
        if (Quat.W < 0.f) {
            Unit.X = 0.f - Unit.X;
            Unit.Y = 0.f - Unit.Y;
            Unit.Z = 0.f - Unit.Z;
            Unit.W = 0.f - Unit.W;
        }
        Parts[0] |= PackPart15(Unit.X) | 0x8000;
        Parts[1] |= PackPart15(Unit.Y) | 0x8000;
        Parts[2] |= PackPart15(Unit.Z);
    }
}

// FCompressedQuat32::Unpack: the turn that was packed. The name is invented.
FQuat FCompressedQuat32::Unpack() const
{
    FQuat Quat;
    DWORD LeftOut = Packed & 0xc0000000;
    if (LeftOut == 0) {
        Quat.Y = UnpackPart10(Packed >> 20 & 1023);
        Quat.Z = UnpackPart10(Packed >> 10 & 1023);
        Quat.W = UnpackPart10(Packed & 1023);
        Quat.X = appSqrt(1.f - Quat.Y * Quat.Y - Quat.Z * Quat.Z - Quat.W * Quat.W);
    } else if (LeftOut == 0x40000000) {
        Quat.X = UnpackPart10(Packed >> 20 & 1023);
        Quat.Z = UnpackPart10(Packed >> 10 & 1023);
        Quat.W = UnpackPart10(Packed & 1023);
        Quat.Y = appSqrt(1.f - Quat.X * Quat.X - Quat.Z * Quat.Z - Quat.W * Quat.W);
    } else if (LeftOut == 0x80000000) {
        Quat.X = UnpackPart10(Packed >> 20 & 1023);
        Quat.Y = UnpackPart10(Packed >> 10 & 1023);
        Quat.W = UnpackPart10(Packed & 1023);
        Quat.Z = appSqrt(1.f - Quat.X * Quat.X - Quat.Y * Quat.Y - Quat.W * Quat.W);
    } else {
        Quat.X = UnpackPart10(Packed >> 20 & 1023);
        Quat.Y = UnpackPart10(Packed >> 10 & 1023);
        Quat.Z = UnpackPart10(Packed & 1023);
        Quat.W = appSqrt(1.f - Quat.X * Quat.X - Quat.Y * Quat.Y - Quat.Z * Quat.Z);
    }
    return Quat;
}
