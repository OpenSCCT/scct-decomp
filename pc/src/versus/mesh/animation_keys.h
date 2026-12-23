// animation_keys.h -- the packed keys of a bone's movement
#ifndef VERSUS_MESH_ANIMATION_KEYS_H
#define VERSUS_MESH_ANIMATION_KEYS_H

#include "../math/core_math.h"

// A rotation key holds four components in 1/32767 units.
struct FCompressedQuatKey {
    short X, Y, Z, W;

    FCompressedQuatKey() {}
    FCompressedQuatKey(const FQuat &Orientation) 
    {
        X = (short)(Orientation.X * 32767.f);
        Y = (short)(Orientation.Y * 32767.f);
        Z = (short)(Orientation.Z * 32767.f);
        W = (short)(Orientation.W * 32767.f);
    }
    void Set(const FQuat &Orientation)
    {
        X = (short)(Orientation.X * 32767.f);
        Y = (short)(Orientation.Y * 32767.f);
        Z = (short)(Orientation.Z * 32767.f);
        W = (short)(Orientation.W * 32767.f);
    }
    FQuat Unpack() const;                   // 0xc41e0
    __forceinline FQuat UnpackHere() const
    {
        return FQuat(X * (1.0f / 32767.0f), Y * (1.0f / 32767.0f), Z * (1.0f / 32767.0f),
                     W * (1.0f / 32767.0f));
    }
};

// Turns a stored position component, in steps of 1/32, into units.
inline FLOAT UnpackPosition(short Packed)
{
    FLOAT Value = Packed;
    Value *= 1.0f / 32.0f;
    return Value;
}

// A position key holds three components in 1/32 units.
struct FCompressedVectorKey {
    short X, Y, Z;

    FCompressedVectorKey() {}
    FCompressedVectorKey(const FVector &Position) { Set(Position); }
    void Set(const FVector &Position);      // 0xc3910
    __forceinline FVector Unpack() const
    {
        return FVector(UnpackPosition(X), UnpackPosition(Y), UnpackPosition(Z));
    }
};

#endif // VERSUS_MESH_ANIMATION_KEYS_H
