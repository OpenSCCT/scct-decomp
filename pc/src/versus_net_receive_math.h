// versus_net_receive_math.h -- vectors, rotators and coordinate systems of the network update code
//
// Takes the place of unreal_math.h: include it before any header that includes that one.
#ifndef UNREAL_MATH_H
#define UNREAL_MATH_H

#include "versus_build.h"
#include "unreal_types.h"

struct FRotator;

template<class T> inline void Exchange(T &A, T &B)
{
    T Temp = A;
    A = B;
    B = Temp;
}

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    UBOOL operator!=(const FVector &V) const { return X != V.X || Y != V.Y || Z != V.Z; }
};

struct FColor {
    BYTE B, G, R, A;
};

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
    UBOOL operator!=(const FRotator &R) const
    {
        return Pitch != R.Pitch || Yaw != R.Yaw || Roll != R.Roll;
    }
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FCoords operator*(const FCoords &Coords) const;
    FCoords operator/(const FRotator &R) const;
    FCoords Transpose() const;
    FRotator OrthoRotation() const;
};

struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;
extern const FVector *GMath_Zero;    // the zero vector
extern const FVector *GMath_UnitZ;   // straight up

#endif
