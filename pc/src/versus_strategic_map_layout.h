// versus_strategic_map_layout.h -- the actors, level snapshot and matrices the strategic map uses
//
// Classes, members and offsets come from the script classes of the Versus packages. FMatrix and
// AActor::IsInState stay out of line in retail.
#ifndef VERSUS_STRATEGIC_MAP_LAYOUT_H
#define VERSUS_STRATEGIC_MAP_LAYOUT_H

#include "versus_gui_script_layout.h"

inline FVector operator-(const FVector &V) { return FVector(-V.X, -V.Y, -V.Z); }
inline FVector operator*(const FVector &V, FLOAT Scale)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}
inline FVector operator+(const FVector &A, const FVector &B)
{
    return FVector(A.X + B.X, A.Y + B.Y, A.Z + B.Z);
}

inline FVector &operator+=(FVector &A, const FVector &B)
{
    A.X += B.X;
    A.Y += B.Y;
    A.Z += B.Z;
    return A;
}

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V, FLOAT InW)
    {
        X = V.X;
        Y = V.Y;
        Z = V.Z;
        W = InW;
    }
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    __declspec(noinline) FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ,
        const FPlane &InW)
    {
        M[0][0] = InX.X; M[0][1] = InX.Y; M[0][2] = InX.Z; M[0][3] = InX.W;
        M[1][0] = InY.X; M[1][1] = InY.Y; M[1][2] = InY.Z; M[1][3] = InY.W;
        M[2][0] = InZ.X; M[2][1] = InZ.Y; M[2][2] = InZ.Z; M[2][3] = InZ.W;
        M[3][0] = InW.X; M[3][1] = InW.Y; M[3][2] = InW.Z; M[3][3] = InW.W;
    }
    __declspec(noinline) FMatrix operator*(const FMatrix &Other) const;
    __declspec(noinline) void operator*=(const FMatrix &Other);
    FPlane TransformFPlane(const FPlane &Plane) const;
};

extern FMatrix GIdentityMatrix;

// Moves by Delta.
struct FTranslationMatrix : public FMatrix {
    __declspec(noinline) FTranslationMatrix(const FVector &Delta)
        : FMatrix(FPlane(1.f, 0.f, 0.f, 0.f), FPlane(0.f, 1.f, 0.f, 0.f),
              FPlane(0.f, 0.f, 1.f, 0.f), FPlane(Delta.X, Delta.Y, Delta.Z, 1.f))
    {
    }
};

// A box of 2 * Width by 2 * Height, its depth scaled and moved by ZOffset. The name is invented.
struct FOrthographicMatrix : public FMatrix {
    __declspec(noinline) FOrthographicMatrix(FLOAT Width, FLOAT Height, FLOAT ZScale, FLOAT ZOffset)
        : FMatrix(FPlane(1.f / Width, 0.f, 0.f, 0.f), FPlane(0.f, 1.f / Height, 0.f, 0.f),
              FPlane(0.f, 0.f, ZScale, 0.f), FPlane(0.f, 0.f, ZOffset * ZScale, 1.f))
    {
    }
};

// The camera that took the picture of the map.
struct FSnapCamera {
    FVector Position;
    FVector RotationRow0;
    FVector RotationRow1;
    FVector RotationRow2;
    INT     FOV;
    FLOAT   TargetDistance;
};

// One floor of the map: where it starts and its picture.
struct FSnapCameraFloor {
    FLOAT     FloorZ;
    UTexture *FloorMapTexture;
};

// Engine.LevelInfo
class ALevelInfo : public UObject {
public:
    BYTE                     unk_28[0x35c - 0x28];
    FSnapCamera              SnapshotCamera;
    TArray<FSnapCameraFloor> MapFloors;
};

// Engine.Actor
class AActor : public UObject {
public:
    BYTE        unk_28[0x80 - 0x28];
    FVector     Location;
    BYTE        unk_8c[0xe0 - 0x8c];
    FRotator    Rotation;
    BYTE        unk_ec[0x1a0 - 0xec];
    ALevelInfo *Level;

    __declspec(noinline) UBOOL IsInState(FName State);
};

// Engine.Pawn
class APawn : public AActor {
};

// Engine.PlayerController
class APlayerController : public AActor {
public:
    BYTE   unk_1a4[0x2fc - 0x1a4];
    APawn *Pawn;

};


struct FStateFrame {
    BYTE     unk_00[0x18];
    UStruct *StateNode;
};

// AActor::IsInState: the state running or one it extends is called State
inline UBOOL AActor::IsInState(FName State)
{
    if (StateFrame)
        for (UStruct *Test = StateFrame->StateNode; Test; Test = Test->GetSuperStruct())
            if (Test->GetFName() == State)
                return 1;
    return 0;
}

#endif // VERSUS_STRATEGIC_MAP_LAYOUT_H
