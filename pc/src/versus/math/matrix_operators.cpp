// matrix_operators.cpp -- products of matrices, and spheres and planes moved by a matrix
//
// FMatrix::operator* is the UE2 FMatrix product returning by value.

#include "../build.h"
#include "core_math.h"
#include "matrix_product.inl"
#include "../lib/directx/d3d8_device.h"
#include "../../unreal_types.h"
#include "matrix_determinant.inl"

class UD3DRenderDevice;

struct FD3DDeferredState
{
    UD3DRenderDevice *RenDev;                   // +0x000
    char unk_4[0x4c8 - 0x4];
    DWORD DirtyFlags;                           // +0x4c8
    char unk_4cc[0xe34 - 0x4cc];
    IDirect3DBaseTexture8 *Textures[8];         // +0xe34

    inline void SetTexture(DWORD Stage, IDirect3DBaseTexture8 *Texture);
    inline void SetDirty(DWORD Flag) { DirtyFlags |= Flag; }
};

class UD3DRenderDevice
{
public:
    char unk_0[0x41d4];
    DWORD NumTextureStages;
    char unk_41d8[0x46a4 - 0x41d8];
    IDirect3DDevice8 *Direct3DDevice8;
    char unk_46a8[0x2fb58 - 0x46a8];
    FD3DDeferredState DeferredState;
};

class FD3DRenderInterface
{
public:
    char unk_0[0x108];
    UD3DRenderDevice *RenDev;                   // +0x108

    void UnbindTextures();
};

// FD3DRenderInterface::UnbindTextures
void FD3DRenderInterface::UnbindTextures()
{
    for (DWORD i = 0; i < RenDev->NumTextureStages; i++)
        RenDev->DeferredState.SetTexture(i, 0);
    RenDev->DeferredState.SetDirty(0x400);
}

inline void FD3DDeferredState::SetTexture(DWORD Stage, IDirect3DBaseTexture8 *Texture)
{
    RenDev->Direct3DDevice8->SetTexture(Stage, Texture);
    Textures[Stage] = Texture;
}

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// The larger of two numbers that are not negative, compared by their bits.
inline FLOAT FloatMax(FLOAT A, FLOAT B)
{
    if (*(DWORD *)&A < *(DWORD *)&B)
        return B;
    return A;
}

// FSphere::TransformBy
FSphere FSphere::TransformBy(const FMatrix &M) const
{
    FVector Center = M.TransformFVector(*this);
    FVector XAxis(M.M[0][0], M.M[0][1], M.M[0][2]);
    FVector YAxis(M.M[1][0], M.M[1][1], M.M[1][2]);
    FVector ZAxis(M.M[2][0], M.M[2][1], M.M[2][2]);
    FLOAT Scale = appSqrt(FloatMax(XAxis.SizeSquared(),
                                   FloatMax(YAxis.SizeSquared(), ZAxis.SizeSquared())));
    return FSphere(Center, Scale * W);
}

// The executable names none of these math types and functions. The names follow the recorded
// callers in collision/model_line_check.cpp and are not confirmed by evidence.

// FPlane::TransformByUsingAdjointT: carries a plane through a transform whose transposed adjoint is
// known. The normal is turned by the adjoint and made unit length. It changes side where the
// determinant is negative.
FPlane FPlane::TransformByUsingAdjointT(const FMatrix &Transform, const FMatrix &Adjoint) const
{
    FVector Normal = Adjoint.TransformNormal(*this).SafeNormal();
    if (Transform.Determinant() < 0.f)
        Normal *= -1.f;
    return FPlane(Transform.TransformFVector(*this * W), Normal);
}

// Scaffolding for the link, not part of the units.
void Driver_7b110(FMatrix *Out, const FMatrix *A, const FMatrix *B) { *Out = *A * *B; }
void Driver_7b350(FD3DRenderInterface *RI) { RI->UnbindTextures(); }

void Driver_117db0(FSphere *Out, const FSphere *Sphere, const FMatrix *M)
{
    Out[0] = Sphere[0].TransformBy(M[0]);
    Out[1] = Sphere[1].TransformBy(M[1]);
}

void Driver_PlaneTransform(FPlane *Planes, const FMatrix *Transforms, INT Index)
{
    Planes[0] = Planes[1].TransformByUsingAdjointT(Transforms[Index], Transforms[1]);
    Planes[Index] = Planes[Index + 3].TransformByUsingAdjointT(Transforms[2], Transforms[Index]);
}
