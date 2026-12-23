// versus_coords_transform.h -- vectors and coordinate systems with their transforms expanded inline
//
// Retail emits ASMTransformPoint (0x40a30) and ASMTransformVector (0x40ab0) on their own and also
// expands them inside callers. Both are hand-written x87 blocks: every copy has this instruction
// order and loads its three pointers from stack slots.
#ifndef VERSUS_COORDS_TRANSFORM_H
#define VERSUS_COORDS_TRANSFORM_H

#include "versus_build.h"
#include "unreal_types.h"

class FCoords;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector &operator+=(const FVector &V) { X += V.X; Y += V.Y; Z += V.Z; return *this; }
    FVector TransformVectorBy(const FCoords &Coords) const;
};

struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
};

class FCoords {
public:
    FVector Origin, XAxis, YAxis, ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FCoords &operator*=(const FCoords &Coords);             // 0x40ca0
    FCoords operator*(const FCoords &Coords) const;         // 0x92d00
    FCoords operator/(const FRotator &Rot) const;           // 0x411a0
    FCoords Transpose() const;                              // 0x92c40
    FCoords ApplyPivot(const FCoords &CoordsB) const;       // 0x503c0
    FRotator OrthoRotation() const;                         // 0x50770
};

struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;

#include "versus_asm_transform_vector.h"

__forceinline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

#endif
