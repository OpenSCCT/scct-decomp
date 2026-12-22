// versus_projector_matrix.h -- types for the projector's frustum and texture matrix (Versus)
//
// Member names of the script classes come from the retail packages. Members the unit does not touch
// are named by offset.
#ifndef VERSUS_PROJECTOR_MATRIX_H
#define VERSUS_PROJECTOR_MATRIX_H

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;
typedef double DOUBLE;

extern "C" DOUBLE __cdecl sqrt(DOUBLE X);
extern "C" DOUBLE __cdecl cos(DOUBLE X);
extern "C" DOUBLE __cdecl fabs(DOUBLE X);
#pragma intrinsic(sqrt, cos, fabs)

#include "versus_app_memzero.h"

#define PI (3.1415926535897932f)

inline FLOAT appSqrt(FLOAT X) { return (FLOAT)sqrt(X); }
inline FLOAT appCos(FLOAT X) { return (FLOAT)cos(X); }
inline FLOAT Abs(FLOAT X) { return (FLOAT)fabs(X); }
__forceinline FLOAT Sgn(FLOAT X) { return X < 0.f ? -1.f : (X > 0.f ? 1.f : 0.f); }

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}

    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator/(const FLOAT &Scale) const
    {
        FLOAT RScale = 1.f / Scale;
        return FVector(X * RScale, Y * RScale, Z * RScale);
    }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    FVector SafeNormal() const;
};

inline FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &InBase, const FVector &InNormal)
    {
        FLOAT Distance = InBase | InNormal;
        X = InNormal.X;
        Y = InNormal.Y;
        Z = InNormal.Z;
        W = Distance;
    }
    FPlane(const FVector &A, const FVector &B, const FVector &C);
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FMatrix operator*(const FMatrix &Other) const;
    FLOAT Determinant() const;
    FMatrix Inverse() const;
};

extern FMatrix GIdentityMatrix;

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ);

    FCoords &operator/=(const FRotator &Rot);
    FCoords operator/(const FRotator &Rot) const;
    FMatrix Matrix() const;
};

struct FGlobalMath {
    FCoords UnitCoords;
};

extern FGlobalMath GMath;
extern const FVector *GMath_Zero;
extern const FVector *GMath_UnitX;

// An empty box is marked by Min.X - Max.X == 1.
class UnnamedBox_4f800 {
public:
    FVector Min;
    FVector Max;

    // The name is a guess.
    void Init()
    {
        Min = *GMath_UnitX;
        Max = *GMath_Zero;
    }
    UnnamedBox_4f800 &operator+=(const FVector &Other);
};

class UMaterial {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT MaterialUSize(); // slot 26, vtable offset +0x68; the name is a guess
    virtual INT MaterialVSize(); // slot 27, vtable offset +0x6c; the name is a guess
};

class UTexture : public UMaterial {
public:
    BYTE unk_04[0x50 - 0x04];
    INT VSize; // 0x50
};

class FProjectorRenderInfo {
public:
    BYTE unk_00[0x24];
    FMatrix Matrix;    // 0x24
    FMatrix InvMatrix; // 0x64
};

enum { PHYS_Rotating = 3 };

class AActor {
public:
    virtual void VirtualSlot0(); // stands for the actor's virtual functions

    BYTE unk_04[0x80 - 0x04];
    FVector Location;   // 0x80
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;  // 0xe0
    BYTE unk_ec[0x23c - 0xec];
    FLOAT DrawScale;    // 0x23c
    BYTE unk_240[0x2d8 - 0x240];
    BYTE Physics;       // 0x2d8
    BYTE unk_2d9[0x2f8 - 0x2d9];
};

class AProjector : public AActor {
public:
    FPlane FrustumPlanes[6];     // 0x2f8
    FVector FrustumVertices[8];  // 0x358
    FMatrix GradientMatrix;      // 0x3b8
    FMatrix Matrix;              // 0x3f8
    FVector OldLocation;         // 0x438
    UnnamedBox_4f800 Box;        // 0x444
    INT FOV;                     // 0x45c
    INT MaxTraceDistance;        // 0x460
    FProjectorRenderInfo *RenderInfo; // 0x464
    UTexture *GradientTexture;   // 0x468
    UMaterial *ProjTexture;      // 0x46c
    BYTE unk_470[0x478 - 0x470];
    BITFIELD unk_478_b0 : 9;     // 0x478
    BITFIELD bGradient : 1;

    virtual void CalcMatrix(); // slot 81, vtable offset +0x144
};

#endif
