// scene_node_matrices.cpp -- the view and projection matrices of a camera scene node

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#define VERSUS_PLANE_FLOATS_CALLED   // retail calls the copy out of line
#include "../build.h"
#include "../../unreal_types.h"
#include "../math/clipping_planes.h"
#include "../math/core_perspective_matrix.h"
#include "../materials/base_texture.h"

class UViewport;
class FRenderInterface;

#define PI (3.1415926535897932)

class UViewport {
public:
    BYTE  unk_0[0xa0];
    INT   SizeX, SizeY;                     // +0xa0
    FLOAT unk_a8;                           // +0xa8, scales the view's first axis
    FLOAT AspectRatio;                      // +0xac
};

class FSceneNode {
public:
    virtual ~FSceneNode() {}

    UViewport     *Viewport;
    FRenderTarget *RenderTarget;
    FSceneNode    *Parent;
    INT            Recursion;
    FMatrix        WorldToCamera;           // +0x14
    FMatrix        CameraToWorld;           // +0x54
    FMatrix        CameraToScreen;          // +0x94
    FMatrix        ScreenToCamera;          // +0xd4
    FMatrix        WorldToScreen;           // +0x114
    FMatrix        ScreenToWorld;           // +0x154
    FVector        ViewOrigin;              // +0x194
    FVector        CameraX;                 // +0x1a0
    FVector        CameraY;                 // +0x1ac
    FLOAT          Determinant;             // +0x1b8
};

class FLevelSceneNode : public FSceneNode {
public:
    BYTE unk_1bc[0x1d8 - 0x1bc];
};

class FCameraSceneNode : public FLevelSceneNode {
public:
    void UpdateMatrices();

    FRotator ViewRotation;                  // +0x1d8
    FLOAT    FovAngle;                      // +0x1e4
};

// FCameraSceneNode::UpdateMatrices
void FCameraSceneNode::UpdateMatrices()
{
    WorldToCamera = FTranslationMatrix(-ViewOrigin);
    WorldToCamera *= FInverseRotationMatrix(ViewRotation);
    WorldToCamera *= FMatrix(FPlane(0.f, 0.f, 1.f, 0.f),
                             FPlane(Viewport->unk_a8, 0.f, 0.f, 0.f),
                             FPlane(0.f, Viewport->AspectRatio, 0.f, 0.f),
                             FPlane(0.f, 0.f, 0.f, 1.f));
    CameraToWorld = WorldToCamera.Inverse();

    FLOAT HalfFov = FovAngle * (FLOAT)(PI / 360.0);
    CameraToScreen = FPerspectiveMatrix(HalfFov, HalfFov, 1.f,
                                        (FLOAT)RenderTarget->GetWidth() / RenderTarget->GetHeight(),
                                        GNearClippingPlane, GFarClippingPlane);
    ScreenToCamera = CameraToScreen.Inverse();
    WorldToScreen = WorldToCamera * CameraToScreen;
    ScreenToWorld = ScreenToCamera * CameraToWorld;
    Determinant = WorldToScreen.Determinant();
    CameraX = ScreenToWorld.TransformNormal(FVector(2.f / Viewport->SizeX, 0.f, 0.f));
    CameraY = ScreenToWorld.TransformNormal(FVector(0.f, 2.f / Viewport->SizeY, 0.f));
}

// Scaffolding for the link, not part of the unit.
void Driver_116670(FCameraSceneNode *Node, FCameraSceneNode *Other)
{
    Node->UpdateMatrices();
    Other->UpdateMatrices();
}

// The link reads the functions below as context. Other sources record them.

extern "C" double __cdecl tan(double);
#pragma intrinsic(tan)

inline FLOAT appTan(FLOAT Value) { return (FLOAT)tan(Value); }

// FPerspectiveMatrix::FPerspectiveMatrix
FPerspectiveMatrix::FPerspectiveMatrix(FLOAT FOVX, FLOAT FOVY, FLOAT MultFOVX, FLOAT MultFOVY,
                                       FLOAT MinZ, FLOAT MaxZ)
    : FMatrix(FPlane(MultFOVX / appTan(FOVX), 0.f, 0.f, 0.f),
              FPlane(0.f, MultFOVY / appTan(FOVY), 0.f, 0.f),
              FPlane(0.f, 0.f, MaxZ / (MaxZ - MinZ), 1.f),
              FPlane(0.f, 0.f, -MinZ * (MaxZ / (MaxZ - MinZ)), 0.f))
{
}

// FInverseRotationMatrix::FInverseRotationMatrix
__declspec(noinline) FInverseRotationMatrix::FInverseRotationMatrix(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(-Rot.Yaw, &S, &C);
    FPlane W(GMath_Zero, 1.f);
    *(FMatrix *)this = FMatrix(FPlane(+C, +S, 0.f, 0.f), FPlane(-S, +C, 0.f, 0.f),
                               FPlane(GMath_UnitZ, 0.f), W);
    GMath.SinCos(-Rot.Pitch, &S, &C);
    *this *= FMatrix(FPlane(+C, 0.f, +S, 0.f), FPlane(GMath_UnitY, 0.f),
                     FPlane(-S, 0.f, +C, 0.f), W);
    GMath.SinCos(-Rot.Roll, &S, &C);
    *this *= FMatrix(FPlane(GMath_UnitX, 0.f), FPlane(0.f, +C, -S, 0.f),
                     FPlane(0.f, +S, +C, 0.f), W);
}

// FMatrix::operator*=
__declspec(noinline) void FMatrix::operator*=(const FMatrix &Other)
{
    FMatrix Result;
    Result.M[0][0] = M[0][0] * Other.M[0][0] + M[0][1] * Other.M[1][0] + M[0][2] * Other.M[2][0] + M[0][3] * Other.M[3][0];
    Result.M[0][1] = M[0][0] * Other.M[0][1] + M[0][1] * Other.M[1][1] + M[0][2] * Other.M[2][1] + M[0][3] * Other.M[3][1];
    Result.M[0][2] = M[0][0] * Other.M[0][2] + M[0][1] * Other.M[1][2] + M[0][2] * Other.M[2][2] + M[0][3] * Other.M[3][2];
    Result.M[0][3] = M[0][0] * Other.M[0][3] + M[0][1] * Other.M[1][3] + M[0][2] * Other.M[2][3] + M[0][3] * Other.M[3][3];

    Result.M[1][0] = M[1][0] * Other.M[0][0] + M[1][1] * Other.M[1][0] + M[1][2] * Other.M[2][0] + M[1][3] * Other.M[3][0];
    Result.M[1][1] = M[1][0] * Other.M[0][1] + M[1][1] * Other.M[1][1] + M[1][2] * Other.M[2][1] + M[1][3] * Other.M[3][1];
    Result.M[1][2] = M[1][0] * Other.M[0][2] + M[1][1] * Other.M[1][2] + M[1][2] * Other.M[2][2] + M[1][3] * Other.M[3][2];
    Result.M[1][3] = M[1][0] * Other.M[0][3] + M[1][1] * Other.M[1][3] + M[1][2] * Other.M[2][3] + M[1][3] * Other.M[3][3];

    Result.M[2][0] = M[2][0] * Other.M[0][0] + M[2][1] * Other.M[1][0] + M[2][2] * Other.M[2][0] + M[2][3] * Other.M[3][0];
    Result.M[2][1] = M[2][0] * Other.M[0][1] + M[2][1] * Other.M[1][1] + M[2][2] * Other.M[2][1] + M[2][3] * Other.M[3][1];
    Result.M[2][2] = M[2][0] * Other.M[0][2] + M[2][1] * Other.M[1][2] + M[2][2] * Other.M[2][2] + M[2][3] * Other.M[3][2];
    Result.M[2][3] = M[2][0] * Other.M[0][3] + M[2][1] * Other.M[1][3] + M[2][2] * Other.M[2][3] + M[2][3] * Other.M[3][3];

    Result.M[3][0] = M[3][0] * Other.M[0][0] + M[3][1] * Other.M[1][0] + M[3][2] * Other.M[2][0] + M[3][3] * Other.M[3][0];
    Result.M[3][1] = M[3][0] * Other.M[0][1] + M[3][1] * Other.M[1][1] + M[3][2] * Other.M[2][1] + M[3][3] * Other.M[3][1];
    Result.M[3][2] = M[3][0] * Other.M[0][2] + M[3][1] * Other.M[1][2] + M[3][2] * Other.M[2][2] + M[3][3] * Other.M[3][2];
    Result.M[3][3] = M[3][0] * Other.M[0][3] + M[3][1] * Other.M[1][3] + M[3][2] * Other.M[2][3] + M[3][3] * Other.M[3][3];
    *this = Result;
}
