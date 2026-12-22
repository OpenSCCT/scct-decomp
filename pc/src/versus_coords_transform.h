// versus_coords_transform.h -- vectors and coordinate systems with their transforms expanded inline
//
// Retail emits ASMTransformPoint (0x40a30) and ASMTransformVector (0x40ab0) on their own and also
// expands them inside callers. Both are hand-written x87 blocks: every copy has this instruction
// order and loads its three pointers from stack slots.
#ifndef VERSUS_COORDS_TRANSFORM_H
#define VERSUS_COORDS_TRANSFORM_H

typedef float FLOAT;
typedef int INT;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef unsigned long DWORD;
typedef DWORD UBOOL;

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

__forceinline void ASMTransformVector(const FCoords &Coords, const FVector &InVector,
                                      FVector &OutVector)
{
    __asm {
        mov esi, InVector
        mov edx, Coords
        mov edi, OutVector
        fld dword ptr [esi]
        fld dword ptr [esi + 4]
        fxch
        fld dword ptr [esi + 8]
        fxch
        fld st(0)
        fmul dword ptr [edx + 12]
        fld st(1)
        fmul dword ptr [edx + 24]
        fxch st(2)
        fmul dword ptr [edx + 36]
        fxch st(4)
        fld st(0)
        fmul dword ptr [edx + 16]
        fld st(1)
        fmul dword ptr [edx + 28]
        fxch st(2)
        fmul dword ptr [edx + 40]
        fxch
        faddp st(3), st(0)
        faddp st(5), st(0)
        faddp st(2), st(0)
        fxch st(2)
        fld st(0)
        fmul dword ptr [edx + 20]
        fld st(1)
        fmul dword ptr [edx + 32]
        fxch st(2)
        fmul dword ptr [edx + 44]
        fxch
        faddp st(4), st(0)
        faddp st(4), st(0)
        faddp st(1), st(0)
        fxch
        fstp dword ptr [edi]
        fstp dword ptr [edi + 4]
        fstp dword ptr [edi + 8]
    }
}

__forceinline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

#endif
