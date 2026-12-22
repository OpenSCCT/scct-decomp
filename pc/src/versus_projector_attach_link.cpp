// versus_projector_attach_link.cpp -- the constructor of a projector's render information
//
// Context for the link, never a unit of its own. The body follows the recorded unit at 0xc63c0.
#include "versus_projector_attach_types.h"

void appMemcpy(void *Dest, const void *Src, INT Count);
extern FMatrix GIdentityMatrix;

// FMatrix::Inverse (0x53af0)
// FAKEMATCH: the original is the full inverse at 0x53af0; this one has its register use
FMatrix FMatrix::Inverse() const
{
    FMatrix Result;
    FLOAT Det = Determinant();
    if (Det == 0.f)
        return GIdentityMatrix;
    FLOAT Scale = 1.f / Det;
    for (INT i = 0; i < 4; i++)
        for (INT j = 0; j < 4; j++)
            Result.M[i][j] = Scale * M[j][i];
    return Result;
}

inline FVector MakeVector(FLOAT X, FLOAT Y, FLOAT Z)
{
    FVector Result;
    Result.X = X;
    Result.Y = Y;
    Result.Z = Z;
    return Result;
}
inline FVector operator+(const FVector &A, const FVector &B)
{
    return MakeVector(A.X + B.X, A.Y + B.Y, A.Z + B.Z);
}
inline FVector operator-(const FVector &A, const FVector &B)
{
    return MakeVector(A.X - B.X, A.Y - B.Y, A.Z - B.Z);
}
inline FVector operator*(const FVector &A, FLOAT Scale)
{
    return MakeVector(A.X * Scale, A.Y * Scale, A.Z * Scale);
}

// FProjectorRenderInfo::FProjectorRenderInfo (0xc63c0)
__declspec(noinline) FProjectorRenderInfo::FProjectorRenderInfo(AProjector *InProjector,
                                                                FLOAT InExpires)
    : Projector(InProjector), ReferenceCount(0), Expires(InExpires),
      Material(InProjector->ProjTexture), MaterialBlendingOp(InProjector->MaterialBlendingOp),
      FrameBufferBlendingOp(InProjector->FrameBufferBlendingOp), Matrix(InProjector->Matrix)
{
    LastRenderTime[0] = 0;
    LastRenderTime[1] = 0;
    InvMatrix = Matrix.Inverse();
    BoxCenter = (InProjector->Box.Min + InProjector->Box.Max) * 0.5f;
    BoxExtent = (InProjector->Box.Max - InProjector->Box.Min) * 0.5f;
    appMemcpy(FrustumPlanes, InProjector->FrustumPlanes, sizeof(FrustumPlanes));
    GradientTexture = InProjector->GradientTexture;
    WorldToTexture = InProjector->WorldToTexture;
    ProjectorFlags = (InProjector->Box.IsValid ? 1 : 0)
                     | (InProjector->bGradient && InProjector->GradientTexture ? 4 : 0)
                     | (InProjector->bProjectOnUnlit ? 2 : 0)
                     | (InProjector->bProjectOnAlpha ? 8 : 0)
                     | (InProjector->bProjectOnBackfaces ? 0x10 : 0)
                     | (InProjector->bBorderClampMode ? 0x20 : 0);
}
