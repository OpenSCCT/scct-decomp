// versus_scripted_texture_math.h -- vectors, rotators and colours of the script native that draws a
// view into a scripted texture
//
// Takes the place of unreal_math.h: include it before any header that includes that one. A vector
// is copied member by member here.
#ifndef UNREAL_MATH_H
#define UNREAL_MATH_H

#include "versus_build.h"
#include "unreal_types.h"

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
};

struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
};

#endif
