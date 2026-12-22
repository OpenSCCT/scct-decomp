// versus_level_scene_view_link.cpp -- link context for versus_level_scene_view.cpp: the functions it
// calls, so that link-time code generation gives them the retail register conventions
#include "versus_level_scene_view.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

extern const FVector *GMath_Zero;

// 0x117c60
__declspec(noinline) USkeletalMesh *CastToSkeletalMesh(UObject *Object)
{
    if (Object == 0)
        return 0;
    for (UClass *Class = Object->Class; Class != 0; Class = Class->SuperField)
        if (Class == &USkeletalMesh::PrivateStaticClass)
            return (USkeletalMesh *)Object;
    return 0;
}

// 0x50d30
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return *GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// 0xc9c30
__declspec(noinline) FPlane::FPlane(const FVector &A, const FVector &B, const FVector &C)
    : FVector(((B - A) ^ (C - A)).SafeNormal()), W(A | ((B - A) ^ (C - A)).SafeNormal())
{
}

// 0x4ff90, 0x53af0 and 0x7b110: the recorded bodies
#include "versus_matrix_determinant.inl"
#include "versus_matrix_inverse.inl"
#include "versus_matrix_product.inl"

// 0x112c70
__declspec(noinline) FSceneNode::FSceneNode(FSceneNode *InParent)
{
    Parent = InParent;
    Viewport = InParent->Viewport;
    RenderTarget = InParent->RenderTarget;
    Recursion = InParent->Recursion + 1;
    WorldToCamera = InParent->WorldToCamera;
    CameraToScreen = InParent->CameraToScreen;
    ScreenToCamera = InParent->ScreenToCamera;
    CameraToWorld = InParent->CameraToWorld;
    WorldToScreen = InParent->WorldToScreen;
    ScreenToWorld = InParent->ScreenToWorld;
    ViewOrigin = InParent->ViewOrigin;
    CameraX = InParent->CameraX;
    CameraY = InParent->CameraY;
    Determinant = WorldToScreen.Determinant();
}

// Scaffolding for the link, not part of any unit.
void Driver_scene_view_matrices(FMatrix *M, FLOAT *Out)
{
    M[0] = M[1] * M[2];
    M[3] = M[4].Inverse();
    *Out = M[5].Determinant();
}
void Driver_scene_view_plane(FPlane *Out, const FVector *Points)
{
    *Out = FPlane(Points[0], Points[1], Points[2]);
}
UObject *Driver_scene_view_cast(UObject *Object) { return CastToSkeletalMesh(Object); }
FVector Driver_scene_view_normal(const FVector &V) { return V.SafeNormal(); }
